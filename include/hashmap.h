#ifndef HASHMAP_C
#define HASHMAP_C

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct HashMapEntry HashMapEntry;
typedef struct HashMap HashMap;

HashMap* hm_create();
void destroy_hm(HashMap* map);
int hm_put(HashMap* map, const char* key, int value);
int hm_get(HashMap* map, const char* key);
bool hm_contains_key(HashMap* map, const char* key);
int hm_get_or_default(HashMap* map, const char* key, int defaultValue);
bool hm_delete(HashMap* map, const char* key);

#endif