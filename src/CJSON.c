#include "CJSON.h" 
#include "CJSON_Stack.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>
#include <stdbool.h>
#include <locale.h>

#define CJSON_PARSE_COMMA L','

#define CJSON_PARSE_BRACE_OPEN L'{'
#define CJSON_PARSE_BRACE_CLOSE L'}'

#define CJSON_PARSE_ARRAY_BRACE_OPEN L'['
#define CJSON_PARSE_ARRAY_BRACE_CLOSE L']'

#define CJSON_PARSE_STRING_SINGLE L'\''
#define CJSON_PARSE_STRING_DOUBLE L'"'

#define CJSON_PARSE_KEYVALUE_SEPERATOR L':'

#define CJSON_PARSE_ESCAPE L'\\'
#define CJSON_PARSE_NULL_CHAR L'\0'

#define CJSON_PARSE_NULL L"null"
#define CJSON_PARSE_NULL_SIZE 4
#define CJSON_PARSE_TRUE L"true"
#define CJSON_PARSE_TRUE_SIZE 4
#define CJSON_PARSE_FALSE L"false"
#define CJSON_PARSE_FALSE_SIZE 5

#define CJSON_PARSE_NUMBER_EXPONENT_LOWER L'e'
#define CJSON_PARSE_NUMBER_EXPONENT_UPPER L'E'
#define CJSON_PARSE_NUMBER_DECIMAL_POINT L'.'

size_t cJSON_parseOnType(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_Object** p_return);

size_t cJSON_parseString(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_WStringSize* p_return) {
    const wchar_t openedChar = p_start[0];
    size_t i = 1;

    while (i < p_leftOverBufferSize && p_start[i] != CJSON_PARSE_NULL_CHAR) {
        const wchar_t c = p_start[i];

        if (c == CJSON_PARSE_ESCAPE) {
            if (i + 1 >= p_leftOverBufferSize) return 0;
            i += 2;
            continue;
        }

        if (c == openedChar) {
            size_t size = i - 1;

            p_return->data = (cJSON_WString)malloc((size + 1) * sizeof(wchar_t));
            if (!p_return->data) return 0;

            wcsncpy(p_return->data, p_start + 1, size);
            p_return->data[size] = CJSON_PARSE_NULL_CHAR;
            p_return->size = size;

            return i + 1;
        }

        i++;
    }

    return 0;
}

size_t cJSON_parseArray(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_Array* p_return) {
    size_t i = 1;
    p_return->size = 0;
    p_return->data = NULL;

    while (i < p_leftOverBufferSize) {

        while (i < p_leftOverBufferSize && iswspace(p_start[i])) i++;
        if (i >= p_leftOverBufferSize) return 0;

        if (p_start[i] == CJSON_PARSE_ARRAY_BRACE_CLOSE) {
            return i + 1;
        }

        cJSON_Object* element = NULL;
        size_t skipped = cJSON_parseOnType(p_start + i, p_leftOverBufferSize - i, &element);
        if (!skipped || !element) return 0;

        cJSON_Array* newData = (cJSON_Array*)realloc(p_return->data, (p_return->size + 1) * sizeof(cJSON_Object));

        if (!newData) return 0;

        p_return->data = (cJSON_Object*)newData;
        p_return->data[p_return->size] = *element;
        free(element);
        p_return->size++;

        i += skipped;

        while (i < p_leftOverBufferSize && iswspace(p_start[i])) i++;

        if (i >= p_leftOverBufferSize) return 0;

        if (p_start[i] == CJSON_PARSE_COMMA) {
            i++;
            continue;
        }

        if (p_start[i] == CJSON_PARSE_ARRAY_BRACE_CLOSE) {
            return i + 1;
        }

        return 0;
    }

    return 0;
}

size_t cJSON_parseKeyValuePair(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_KeyValue* p_return) {
    size_t i = 0;

    while (i < p_leftOverBufferSize && iswspace(p_start[i])) i++;
    if (i >= p_leftOverBufferSize) return 0;

    cJSON_WStringSize key = { NULL, 0 };
    size_t keySkip = cJSON_parseString(p_start + i, p_leftOverBufferSize - i, &key);
    if (!keySkip) return 0;

    i += keySkip;

    while (i < p_leftOverBufferSize && iswspace(p_start[i])) i++;
    if (i >= p_leftOverBufferSize || p_start[i] != CJSON_PARSE_KEYVALUE_SEPERATOR) {
        free(key.data);
        return 0;
    }

    i++;

    while (i < p_leftOverBufferSize && iswspace(p_start[i])) i++;
    if (i >= p_leftOverBufferSize) {
        free(key.data);
        return 0;
    }

    cJSON_Object* value = NULL;
    size_t valueSkip = cJSON_parseOnType(p_start + i, p_leftOverBufferSize - i, &value);

    if (!valueSkip || !value) {
        free(key.data);
        return 0;
    }

    i += valueSkip;

    p_return->key = key.data;
    p_return->value = value;

    return i;
}

size_t cJSON_parseObject(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_Object** p_return) {

    cJSON_Object* obj = (cJSON_Object*)malloc(sizeof(cJSON_Object));
    if (!obj) return 0;

    obj->type = CJSON_TYPE_OBJECT;
    obj->value.object.root = NULL;

    size_t i = 1;

    while (i < p_leftOverBufferSize && iswspace(p_start[i])) i++;
    if (i >= p_leftOverBufferSize) {
        free(obj);
        return 0;
    }

    if (p_start[i] == CJSON_PARSE_BRACE_CLOSE) {
        *p_return = obj;
        return i + 1;
    }

    while (i < p_leftOverBufferSize) {

        while (i < p_leftOverBufferSize && iswspace(p_start[i])) i++;
        if (i >= p_leftOverBufferSize) break;

        if (p_start[i] == CJSON_PARSE_BRACE_CLOSE) {
            *p_return = obj;
            return i + 1;
        }

        cJSON_KeyValue kv = { 0 };

        size_t kvSkip = cJSON_parseKeyValuePair(p_start + i, p_leftOverBufferSize - i, &kv);
        if (!kvSkip) {
            free(obj);
            return 0;
        }

        i += kvSkip;

        cJSON_BSTree_insert(&obj->value.object, &kv);

        while (i < p_leftOverBufferSize && (p_start[i] == CJSON_PARSE_COMMA || iswspace(p_start[i]))) {
            i++;
        }
    }

    *p_return = obj;
    return i;
}

size_t cJSON_parseInteger(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_Integer* p_return) {
    wchar_t* endPtr = NULL;
    cJSON_Integer value = wcstoll(p_start, &endPtr, 10);

    if (endPtr == p_start) return 0;

    size_t len = (size_t)(endPtr - p_start);
    if (len > p_leftOverBufferSize) return 0;

    *p_return = value;
    return len;
}

size_t cJSON_parseFloat(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_Number* p_return) {
    wchar_t* endPtr = NULL;
    cJSON_Number value = wcstod(p_start, &endPtr);

    if (endPtr == p_start) return 0;

    size_t len = (size_t)(endPtr - p_start);
    if (len > p_leftOverBufferSize) return 0;

    bool hasFloat = false;
    for (size_t i = 0; i < len; i++) {
        wchar_t c = p_start[i];
        if (c == CJSON_PARSE_NUMBER_DECIMAL_POINT ||
            c == CJSON_PARSE_NUMBER_EXPONENT_LOWER ||
            c == CJSON_PARSE_NUMBER_EXPONENT_UPPER) {
            hasFloat = true;
            break;
        }
    }

    if (!hasFloat) return 0;

    *p_return = value;
    return len;
}

size_t cJSON_parseOnType(const cJSON_WString p_start, size_t p_leftOverBufferSize, cJSON_Object** p_return) {

    if (p_leftOverBufferSize == 0) return 0;

    size_t i = 0;
    const wchar_t c = p_start[i];

    if (iswspace(c)) return 0;

    switch (c) {

        case CJSON_PARSE_STRING_DOUBLE:
        case CJSON_PARSE_STRING_SINGLE:
        {
            cJSON_WStringSize str = { NULL, 0 };
            size_t skip = cJSON_parseString(p_start, p_leftOverBufferSize, &str);
            if (!skip) return 0;

            cJSON_Object* obj = (cJSON_Object*)malloc(sizeof(cJSON_Object));
            if (!obj) return 0;

            obj->type = CJSON_TYPE_STRING;
            obj->value.wstr.data = str.data;
            obj->value.wstr.size = str.size;

            *p_return = obj;
            return skip;
        }

        case CJSON_PARSE_ARRAY_BRACE_OPEN:
        {
            cJSON_Array arr = { NULL, 0 };
            size_t skip = cJSON_parseArray(p_start, p_leftOverBufferSize, &arr);
            if (!skip) return 0;

            cJSON_Object* obj = (cJSON_Object*)malloc(sizeof(cJSON_Object));
            if (!obj) return 0;

            obj->type = CJSON_TYPE_ARRAY;
            obj->value.array = arr;

            *p_return = obj;
            return skip;
        }

        case CJSON_PARSE_BRACE_OPEN:
        {
            cJSON_Object* inner = NULL;
            size_t skip = cJSON_parseObject(p_start, p_leftOverBufferSize, &inner);
            if (!skip || !inner) return 0;

            *p_return = inner;
            return skip;
        }

        case L'-':
        case L'0': case L'1': case L'2': case L'3': case L'4':
        case L'5': case L'6': case L'7': case L'8': case L'9':
        {
            wchar_t* endPtr = NULL;
            cJSON_Number value = wcstod(p_start, &endPtr);

            if (endPtr == p_start) {
                return 0;
            }

            size_t skip = (size_t)(endPtr - p_start);
            if (skip > p_leftOverBufferSize) {
                return 0;
            }

            bool isInt = true;

            // detect fractional or exponent part
            for (size_t j = 0; j < skip; j++) {
                const wchar_t wc = p_start[j];
                if (wc == CJSON_PARSE_NUMBER_DECIMAL_POINT || wc == CJSON_PARSE_NUMBER_EXPONENT_LOWER || wc == CJSON_PARSE_NUMBER_EXPONENT_UPPER) {
                    isInt = false;
                    break;
                }
            }

            // also ensure value actually fits integer exactly
            if (isInt) {
                cJSON_Integer asInt = (cJSON_Integer)value;
                if ((cJSON_Number)asInt != value) {
                    isInt = false;
                }
            }

            cJSON_Object* obj = (cJSON_Object*)malloc(sizeof(cJSON_Object));
            if (!obj) return 0;

            if (isInt) {
                obj->type = CJSON_TYPE_INTEGER;
                obj->value.integer = (cJSON_Integer)value;
            } else {
                obj->type = CJSON_TYPE_NUMBER;
                obj->value.number = value;
            }

            *p_return = obj;
            return skip;
        }

        case L't':
        {
            if (p_leftOverBufferSize >= CJSON_PARSE_TRUE_SIZE && wcsncmp(p_start, CJSON_PARSE_TRUE, CJSON_PARSE_TRUE_SIZE) == 0) {
                cJSON_Object* obj = (cJSON_Object*)malloc(sizeof(cJSON_Object));
                if (!obj) return 0;

                obj->type = CJSON_TYPE_TRUE;
                obj->value.boolean = true;

                *p_return = obj;
                return 4;
            }
        } break;

        case L'f':
        {
            if (p_leftOverBufferSize >= CJSON_PARSE_FALSE_SIZE && wcsncmp(p_start, CJSON_PARSE_FALSE, CJSON_PARSE_FALSE_SIZE) == 0) {
                cJSON_Object* obj = (cJSON_Object*)malloc(sizeof(cJSON_Object));
                if (!obj) return 0;

                obj->type = CJSON_TYPE_FALSE;
                obj->value.boolean = false;

                *p_return = obj;
                return 5;
            }
        } break;

        case L'n':
        {
            if (p_leftOverBufferSize >= CJSON_PARSE_NULL_SIZE && wcsncmp(p_start, CJSON_PARSE_NULL, CJSON_PARSE_NULL_SIZE) == 0) {
                cJSON_Object* obj = (cJSON_Object*)malloc(sizeof(cJSON_Object));
                if (!obj) return 0;

                obj->type = CJSON_TYPE_NULL;

                *p_return = obj;
                return 4;
            }
        } break;

        default:
            return 0;
    }

    return 0;
}

cJSON_Object* cJSON_parse(const cJSON_WString p_jsonData, size_t p_bufferSize) {
    cJSON_Object* obj = NULL;
    cJSON_parseObject(p_jsonData, p_bufferSize, &obj);
    return obj;
}



void cJSON_formatObject(cJSON_Object* restrict p_jsonObject, FILE* restrict p_file);

void CJSON_formatBSTreeNode(cJSON_BSTreeNode* restrict node, FILE* restrict p_file) {
    if (node == NULL) {
        return;
    }

    fwprintf(p_file, L"\"%ls\":", node->value->key);
    cJSON_formatObject(node->value->value, p_file);
}

void CJSON_formatBSTree(cJSON_BSTreeNode* restrict p_node, FILE* restrict p_file) {
    if (p_node == NULL) {
        fwprintf(p_file, L"{}");
        return;
    }

    cJSON_Stack_BSTree stack = { NULL };
    cJSON_Stack_BSTree_push(&stack, p_node);

    fwprintf(p_file, L"{");

    while (stack.top) {
        cJSON_BSTreeNode * node = cJSON_Stack_BSTree_pop(&stack);
        CJSON_formatBSTreeNode(node, p_file);
        if (node->left) {
            if (!cJSON_Stack_BSTree_push(&stack, node->left)) {
                goto FAIL;
            }
        }
        if (node->right) {
            if (!cJSON_Stack_BSTree_push(&stack, node->right)) {
                goto FAIL;
            }
        }
        
        if (stack.top) {
            fwprintf(p_file, L",");
        }
    }

    fwprintf(p_file, L"}");
FAIL:
    cJSON_Stack_BSTree_free(&stack);
}

void cJSON_formatObject(cJSON_Object* restrict p_jsonObject, FILE* restrict p_file) {
    switch (p_jsonObject->type) {
        case CJSON_TYPE_STRING:
            fwprintf(p_file, L"\"%ls\"", p_jsonObject->value.wstr.data);
            break;
        case CJSON_TYPE_INTEGER:
            fwprintf(p_file, L"%lld", p_jsonObject->value.integer);
            break;
        case CJSON_TYPE_NUMBER:
            fwprintf(p_file, L"%f", p_jsonObject->value.number);
            break;
        case CJSON_TYPE_TRUE:
            fwprintf(p_file, L"true");
            break;
        case CJSON_TYPE_FALSE:
            fwprintf(p_file, L"false");
            break;
        case CJSON_TYPE_NULL:
            fwprintf(p_file, L"null");
            break;
        case CJSON_TYPE_OBJECT:
            CJSON_formatBSTree(p_jsonObject->value.object.root, p_file);
            break;
        case CJSON_TYPE_ARRAY:
        {
            fwprintf(p_file, L"[");
            for (size_t i = 0; i < p_jsonObject->value.array.size; i++) {
                cJSON_formatObject(&p_jsonObject->value.array.data[i], p_file);
                if (i + 1 < p_jsonObject->value.array.size) {
                    fwprintf(p_file, L",");
                }
            }
            fwprintf(p_file, L"]");
        } break;
        default:
            break;
    }
}

void cJSON_format(cJSON_Object* restrict p_jsonObject, FILE* restrict p_file) {
    cJSON_formatObject(p_jsonObject, p_file);
}





void cJSON_free(cJSON_Object* p_jsonObject) {
    if (!p_jsonObject) return;

    switch (p_jsonObject->type) {

        case CJSON_TYPE_STRING:
            free(p_jsonObject->value.wstr.data);
            p_jsonObject->value.wstr.data = NULL;
            p_jsonObject->value.wstr.size = 0;
            break;

        case CJSON_TYPE_OBJECT:
            cJSON_BSTree_free(&p_jsonObject->value.object);
            break;

        case CJSON_TYPE_ARRAY:
        {
            cJSON_Array* arr = &p_jsonObject->value.array;
            for (size_t i = 0; i < arr->size; i++) {
                cJSON_free(&arr->data[i]);
            }
            free(arr->data);
            arr->data = NULL;
            arr->size = 0;
        } break;

        default:
            break;
    }

    p_jsonObject->type = CJSON_TYPE_NULL;
}