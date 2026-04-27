#include "CJSON_Stack.h"

#include <stdlib.h>
#include <stdbool.h>

int cJSON_Stack_BSTree_push(cJSON_Stack_BSTree* stack, cJSON_BSTreeNode* node) {
    cJSON_StackNode_BSTree* new_node = (cJSON_StackNode_BSTree*)malloc(sizeof(cJSON_StackNode_BSTree));
    if (!new_node) {
        return false;
    }

    new_node->node = node;
    new_node->next = stack->top;
    stack->top = new_node;

    return true;
}

cJSON_BSTreeNode* cJSON_Stack_BSTree_pop(cJSON_Stack_BSTree* stack) {
    if (!stack->top) return NULL;

    cJSON_StackNode_BSTree* stackNode = stack->top;
    cJSON_BSTreeNode* node = stackNode->node;
    stack->top = stack->top->next;
    free(stackNode);

    return node;
}

void cJSON_Stack_BSTree_free(cJSON_Stack_BSTree* stack) {
    while (stack->top) {
        cJSON_StackNode_BSTree* temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
}