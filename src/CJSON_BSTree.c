#include "CJSON.h"
#include "CJSON_BSTree.h"
#include "CJSON_Stack.h"


bool cJSON_BSTree_insert(cJSON_BSTree* p_tree, cJSON_KeyValue* p_kv) {

    cJSON_BSTreeNode* node = (cJSON_BSTreeNode*)malloc(sizeof(cJSON_BSTreeNode));
    if (!node) return false;

    node->value = (cJSON_KeyValue*)malloc(sizeof(cJSON_KeyValue));
    if (!node->value) {
        free(node);
        return false;
    }

    node->left = NULL;
    node->right = NULL;

    node->value->key = p_kv->key;
    node->value->value = p_kv->value;

    if (!p_tree->root) {
        p_tree->root = node;
        return true;
    }

    cJSON_BSTreeNode* current = p_tree->root;

    while (current) {
        int cmp = wcscmp(node->value->key, current->value->key);

        if (cmp < 0) {
            if (!current->left) {
                current->left = node;
                return true;
            }
            current = current->left;
        } else if (cmp > 0) {
            if (!current->right) {
                current->right = node;
                return true;
            }
            current = current->right;
        } else {
            free(node->value);
            free(node);
            return false;
        }
    }

    free(node->value);
    free(node);
    return false;
}

cJSON_Object* cJSON_BSTree_find(cJSON_BSTree* p_tree, const cJSON_WString key) {
    cJSON_BSTreeNode* current = p_tree->root;

    while (current) {
        int cmp = wcscmp(key, current->value->key);

        if (cmp < 0) {
            current = current->left;
        } else if (cmp > 0) {
            current = current->right;
        } else {
            return current->value->value;
        }
    }

    return NULL;
}

void cJSON_BSTree_free(cJSON_BSTree* p_tree) {
    if (!p_tree->root) {
        return;
    }

    cJSON_Stack_BSTree stack = { NULL };
    cJSON_Stack_BSTree_push(&stack, p_tree->root);
    if (!stack.top) {
        return;
    }

    while (stack.top) {
        cJSON_BSTreeNode* node = cJSON_Stack_BSTree_pop(&stack);
        if (!node) {
            break;
        }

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
    }

    p_tree->root = NULL;
    return;

FAIL:
    cJSON_Stack_BSTree_free(&stack);
}