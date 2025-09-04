#include "hashmap.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define SUCCESS 0
#define FAIL 1

typedef struct HashMapEntry{
    char* key;
    int32_t value;
    struct HashMapEntry* next;
}HashMapEntry;

typedef struct HashMap{
    HashMapEntry** bucket;
    uint32_t size;
    size_t capacity;
    float load_factor;
}HashMap;


HashMapEntry* create_entry(const char* key, int32_t value){
    HashMapEntry* node = malloc(sizeof(HashMapEntry));

    if(!node){ return NULL; }

    node->key = malloc(strlen(key) + 1);

    if(!node->key){
        free(node);
        return NULL;
    }

    strcpy(node->key, key);
    node->value = value;
    node->next = NULL;

    return node;
}

uint64_t hash(const char* key){
    uint64_t hash = 14695981039346656037UL;
    uint64_t prime = 1099511628211UL;

    while(*key != '\0'){
        hash ^= *key;
        hash *= prime;
        key++;
    }

    return hash;
}

bool rehash(HashMap* map){

    if(!map){ return false; }

    size_t new_cap = map->capacity * 2;
    HashMapEntry* entry = NULL;
    HashMapEntry* next = NULL;
    HashMapEntry** newBuckets = calloc(new_cap, sizeof(HashMapEntry*));

    if(newBuckets == NULL){ return false; }

    for(size_t i = 0; i < map->capacity; i++){
        entry = map->bucket[i];

        while(entry != NULL){
            next = entry->next;
            size_t idx = hash(entry->key) % new_cap;
            entry->next = newBuckets[idx];
            newBuckets[idx] = entry;
            entry = next;
        }
    }

    free(map->bucket);
    map->bucket = newBuckets;
    map->capacity = new_cap;

    return true;
}

HashMap* hm_create(){
    HashMap* map = malloc(sizeof(HashMap));

    if(!map){ return NULL; }

    map->capacity = 16;
    map->size = 0;
    map->load_factor = 0.75f;
    map->bucket = calloc(map->capacity, sizeof(HashMapEntry*));

    if(!map->bucket){
        free(map);

        return NULL;
    }

    return map;
}

void destroy_hm(HashMap* map){

    if(!map){ return; }

    for(size_t i = 0; i < map->capacity; i++){
        if(map->bucket[i] == NULL){
            continue;
        }

        HashMapEntry* entry = map->bucket[i];

        while (entry != NULL){
            HashMapEntry* next = entry->next;

            free(entry->key);
            free(entry);

            entry = next;
        }
    }
    free(map->bucket);
    free(map);
}

int hm_put(HashMap* map, const char* key, int value){

    if(!map || !key){ return FAIL; }

    uint64_t hashKey = hash(key);
    size_t bucketIndex = hashKey % map->capacity;

    HashMapEntry* entry = map->bucket[bucketIndex];

    if(!entry){
        entry = create_entry(key, value);

        if(!entry){ return FAIL; }

        map->bucket[bucketIndex] = entry;
        map->size++;

        if (map->size > map->capacity * map->load_factor){ rehash(map); }

        return SUCCESS;
    }

    HashMapEntry* prev = NULL;

    while(entry != NULL){

        if(strcmp(entry->key, key) == 0){
        entry->value = value;

        return SUCCESS;
        }
        
        prev = entry;
        entry = entry->next;
    }

    HashMapEntry* new_entry = create_entry(key, value);

    if(!new_entry){ return FAIL; }

    prev->next = new_entry;
    map->size++;

    if (map->size > map->capacity * map->load_factor){ rehash(map); }
    
    return SUCCESS;
}

int hm_get(HashMap* map, const char* key){
    size_t bucketIndex = hash(key) % map->capacity;
    HashMapEntry* entry = map->bucket[bucketIndex];

    while(entry != NULL){

        if(strcmp(entry->key, key) == 0){ return entry->value; }

        entry = entry->next;
    }

    return 0;
}

bool hm_contains_key(HashMap* map, const char* key){

    if(!map || !key){ return false; }

    size_t bucketIndex = hash(key) % map->capacity;
    HashMapEntry* entry = map->bucket[bucketIndex];

    while(entry != NULL){
        if(strcmp(entry->key, key) == 0){ return true; }

        entry = entry->next;
    }

    return false;
}

int hm_get_or_default(HashMap* map, const char* key, int defaultValue){

    if(!map || !key){ return defaultValue; }

    size_t bucketIndex = hash(key) % map->capacity;
    HashMapEntry* entry = map->bucket[bucketIndex];

    while(entry != NULL){

        if(strcmp(entry->key, key) == 0){ return entry->value; }

        entry = entry->next;
    }

    return defaultValue;
}

bool hm_delete(HashMap* map, const char* key){

    if(!map || !key){ return false; }

    size_t bucketIndex = hash(key) % map->capacity;
    HashMapEntry* prev = NULL;
    HashMapEntry* current = map->bucket[bucketIndex];

    while(current != NULL){

        if(strcmp(current->key, key) == 0){

            if(prev == NULL){ map->bucket[bucketIndex] = current->next; }
            else { prev->next = current->next; }

            free(current->key);
            free(current);
            map->size--;

            return true;
        }

        prev = current;
        current = current->next;
    }

    return false;
}