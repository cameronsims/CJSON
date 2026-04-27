#ifndef CJSON_STACK_H
#define CJSON_STACK_H

#include "CJSON_Objects.h"

typedef struct cJSON_StackNode_BSTree {
    cJSON_BSTreeNode* node;
    struct cJSON_StackNode_BSTree* next;
} cJSON_StackNode_BSTree;

typedef struct cJSON_Stack_BSTree {
    cJSON_StackNode_BSTree* top;
} cJSON_Stack_BSTree;


int cJSON_Stack_BSTree_push(cJSON_Stack_BSTree* stack, cJSON_BSTreeNode* node);
cJSON_BSTreeNode* cJSON_Stack_BSTree_pop(cJSON_Stack_BSTree* stack);
void cJSON_Stack_BSTree_free(cJSON_Stack_BSTree* stack);


#endif