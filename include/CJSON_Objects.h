#ifndef CJSON_OBJECTS_H
#define CJSON_OBJECTS_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @enum cJSON_Type
 * @brief Defines what type the JSON object is, use this to determine how to treat the value.
 */
typedef enum cJSON_Type {
    CJSON_TYPE_STRING = 0,
    CJSON_TYPE_INTEGER = 1,
    CJSON_TYPE_NUMBER = 2,
    CJSON_TYPE_OBJECT = 3,
    CJSON_TYPE_ARRAY = 4,
    CJSON_TYPE_TRUE = 5,
    CJSON_TYPE_FALSE = 6,
    CJSON_TYPE_NULL = 7
} cJSON_Type;

typedef wchar_t* cJSON_WString;
typedef int64_t cJSON_Integer;
typedef double cJSON_Number;
typedef bool cJSON_Boolean;

/**
 * @struct cJSON_Object
 * @brief The main struct for a JSON object, it contains the type and the value of the object. The value is a union that can hold any of the possible types of JSON values.
 */
typedef struct cJSON_Object cJSON_Object;

/**
 * @struct cJSON_KeyValue
 * @brief Used to store a key-value pair, used internally for the BSTree implementation. { key: value }
 */
typedef struct cJSON_KeyValue {
    cJSON_WString key;
    cJSON_Object* value;
} cJSON_KeyValue;

/**
 * @struct cJSON_Array
 * @brief Used as a short-hand in the value union, stores a size and a list of objects.
 */
typedef struct cJSON_Array {
    cJSON_Object* data;
    size_t size;
} cJSON_Array;

/**
 * @struct cJSON_BSTreeNode
 * @brief Used to hold to one key value pair and information on it's children.
 */
typedef struct cJSON_BSTreeNode {
    cJSON_KeyValue* value;
    struct cJSON_BSTreeNode* left, * right;
} cJSON_BSTreeNode;

/**
 * @struct cJSON_BSTree
 * @brief Used to hold to hold many key-value pairs, used internally for the object type.
 */
typedef struct cJSON_BSTree {
    cJSON_BSTreeNode* root;
} cJSON_BSTree;

/**
 * @struct cJSON_WStringSize
 * @brief Holds a string, and it's allocated size.
 */
typedef struct cJSON_WStringSize {
    cJSON_WString data;
    size_t size;
} cJSON_WStringSize;

/**
 * @union cJSON_Value
 * @brief Holds the value in an associated object, use the type to find out what value to use.
 * 
 * CJSON_TYPE_STRING : A wide string, use .wstr to access it.
 * CJSON_TYPE_INTEGER: A 64-bit signed integer, use .integer to access it.
 * CJSON_TYPE_NUMBER : A double-precision floating point, use .number to access it.
 * CJSON_TYPE_OBJECT : Use function cJSON_find($parent_object) to get the value.
 * CJSON_TYPE_ARRAY  : Use (cJSON_Array) array to access it. 
 * CJSON_TYPE_TRUE   : Manually handle this yourself.
 * CJSON_TYPE_FALSE  : Manually handle this yourself.
 * CJSON_TYPE_NULL   : Manually handle this yourself.
 * 
 */
typedef union cJSON_Value {
    cJSON_WStringSize wstr;
    cJSON_Integer integer;
    cJSON_Number number;
    cJSON_Boolean boolean;
    cJSON_BSTree object;
    cJSON_Array array;
} cJSON_Value;

/**
 * @struct cJSON_Object
 * @brief Defines a JSON object, please see cJSON_Value and cJSON_Type for how to access data.
 */
typedef struct cJSON_Object {
    cJSON_Type type;
    cJSON_Value value;
} cJSON_Object;

#endif