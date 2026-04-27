#include "CJSON.h"

#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>
#include <locale.h>

static int fail(const wchar_t* msg) {
    wprintf(L"FAIL: %ls\n", msg);
    return 1;
}

int main() {
    setlocale(LC_ALL, "");

    wchar_t* jsonBuffer =
        L"{"
        L"    \"obj\":  {},"
        L"    \"arr\":\t[],"
        L"    \"str\":\t\"\","
        L"    \"num\":    5,"
        L"    \"flt\": 5.5,"
        L"    \"bool\":true,"
        L"    \"null\":null,"
        L"    \"nested\": {"
        L"        \"a\": [1, \"x\", false, null, {}]"
        L"    }"
        L"}";

    cJSON_Object* obj = cJSON_parse(jsonBuffer, wcslen(jsonBuffer));
    if (!obj || obj->type != CJSON_TYPE_OBJECT) 
        return fail(L"parse failed");

    cJSON_Object* o = cJSON_find(obj, L"obj");
    if (!o || o->type != CJSON_TYPE_OBJECT || o->value.object.root != NULL) 
        return fail(L"obj invalid");

    cJSON_Object* str = cJSON_find(obj, L"str");
    if (!str || str->type != CJSON_TYPE_STRING || wcscmp(str->value.wstr.data, L"") != 0)
        return fail(L"str invalid");

    cJSON_Object* num = cJSON_find(obj, L"num");
    if (!num || num->type != CJSON_TYPE_INTEGER || num->value.integer != 5)
        return fail(L"num invalid");

    cJSON_Object* flt = cJSON_find(obj, L"flt");
    if (!flt || flt->type != CJSON_TYPE_NUMBER|| flt->value.number != 5.5)
        return fail(L"flt invalid");

    cJSON_Object* boolean = cJSON_find(obj, L"bool");
    if (!boolean || boolean->type != CJSON_TYPE_TRUE || boolean->value.boolean != true)
        return fail(L"bool invalid");

    cJSON_Object* nullv = cJSON_find(obj, L"null");
    if (!nullv || nullv->type != CJSON_TYPE_NULL)
        return fail(L"null invalid");

    cJSON_Object* nested = cJSON_find(obj, L"nested");
    if (!nested || nested->type != CJSON_TYPE_OBJECT)
        return fail(L"nested invalid");

    cJSON_Object* arr = cJSON_find(nested, L"a");
    if (!arr || arr->type != CJSON_TYPE_ARRAY || arr->value.array.size != 5)
        return fail(L"array invalid");

    cJSON_Object* a0 = &arr->value.array.data[0];
    if (a0->type != CJSON_TYPE_INTEGER || a0->value.integer != 1)
        return fail(L"arr[0] invalid");

    cJSON_Object* a1 = &arr->value.array.data[1];
    if (a1->type != CJSON_TYPE_STRING || wcscmp(a1->value.wstr.data, L"x") != 0)
        return fail(L"arr[1] invalid");

    cJSON_Object* a2 = &arr->value.array.data[2];
    if (a2->type != CJSON_TYPE_FALSE || a2->value.boolean != false)
        return fail(L"arr[2] invalid");

    cJSON_Object* a3 = &arr->value.array.data[3];
    if (a3->type != CJSON_TYPE_NULL)
        return fail(L"arr[3] invalid");

    cJSON_Object* a4 = &arr->value.array.data[4];
    if (a4->type != CJSON_TYPE_OBJECT)
        return fail(L"arr[4] invalid");

    cJSON_format(obj, stdout);
    cJSON_free(obj);
    return 0;
}