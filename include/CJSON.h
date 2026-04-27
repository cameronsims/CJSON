#ifndef CJSON_H
#define CJSON_H

#include "CJSON_Objects.h"
#include "CJSON_BSTree.h"

#include <wchar.h>
#include <stdlib.h>

/**
 * @fn cJSON_find 
 * @brief Finds a value in a JSON object by its key.
 * 
 * @param obj The JSON object to search.
 * @param key The key to search for.
 * @returns NULL if the key is not found, otherwise a pointer to the corresponding cJSON_Object.
 */
inline cJSON_Object* cJSON_find(cJSON_Object* obj, const cJSON_WString key) {
    if (obj == NULL || obj->type != CJSON_TYPE_OBJECT) {
        return NULL;
    }

    return cJSON_BSTree_find(&obj->value.object, key);
}

/**
 * @fn cJSON_parse
 * @brief Parses a JSON buffer based on a wide string and returns the corresponding JSON object.
 *
 * @param p_buffer The pointer to the buffer that we're reading from.
 * @param p_bufferSize The size of the buffer.
 * @returns Null if the object is invalid, otherwise a pointer to the cJSON_Object.
 */
cJSON_Object* cJSON_parse(const cJSON_WString p_buffer, size_t p_bufferSize);

/**
 * @fn cJSON_format
 * @brief Formats the JSON object into a file stream.
 *
 * @param p_jsonObject The object that we're reading from.
 * @param p_file The file stream we're writing to.
 */
void cJSON_format(cJSON_Object* restrict p_jsonObject, FILE* restrict p_file);

/**
 * @fn cJSON_free
 * @brief Frees any memory associated with the JSON object.
 *
 * @param p_jsonObject The object that we're freeing.
 */
void cJSON_free(cJSON_Object* p_jsonObject);


#endif