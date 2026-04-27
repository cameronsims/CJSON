#ifndef CJSON_BSTREE_H
#define CJSON_BSTREE_H

#include "CJSON_Objects.h"

#include <stdbool.h>
#include <stdint.h>
#include <wchar.h>

/**
 * @fn cJSON_find
 * @brief Finds a value in a JSON object by its key.
 *
 * @param obj The JSON object to search.
 * @param key The key to search for.
 * @returns NULL if the key is not found, otherwise a pointer to the corresponding cJSON_Object.
 */
bool cJSON_BSTree_insert(cJSON_BSTree* p_tree, cJSON_KeyValue* p_kv);

/**
 * @fn cJSON_BSTree_find
 * @brief Finds a value in a BSTree object by its key.
 *
 * @param p_tree The bstree that we're finding the key from.
 * @param p_key The key to search for.
 * @returns NULL if the key is not found, otherwise a pointer to the corresponding cJSON_Object.
 */
cJSON_Object* cJSON_BSTree_find(cJSON_BSTree* p_tree, const cJSON_WString p_key);

/**
 * @fn cJSON_BSTree_free
 * @brief Frees the BSTree.
 *
 * @param p_tree The bstree that we're freeing.
 */
void cJSON_BSTree_free(cJSON_BSTree* p_tree);


#endif