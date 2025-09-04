# HashMap API Documentation

This document lists the main functions currently available.  
Error handling is minimal and may change in the future.

---

## `HashMap* hm_create()`
Create a new, empty HashMap.

- **Parameters:** none
- **Returns:** pointer to a newly allocated `HashMap`  
- **Notes:** Must be destroyed later with `destroy_hm`.

---

## `void destroy_hm(HashMap* map)`
Destroy a HashMap and free all associated memory.

- **Parameters:**
  - `map`: pointer to the HashMap
- **Returns:** nothing
- **Notes:** After this call, the pointer becomes invalid.  
  Current prototype assumes all keys are strings allocated by the map itself.

---

## `int hm_put(HashMap* map, const char* key, int value)`
Insert or update a key/value pair.

- **Parameters:**
  - `map`: pointer to the HashMap
  - `key`: null-terminated string
  - `value`: integer value
- **Returns:** currently `1` on success, `0` on failure
- **Notes:** May trigger rehash if load factor is exceeded.

---

## `int hm_get(HashMap* map, const char* key)`
Retrieve the value associated with a key.

- **Parameters:**
  - `map`: pointer to the HashMap
  - `key`: null-terminated string
- **Returns:**  
  - The **integer value** if the key exists  
  - `0` (or undefined) if not found
- **Notes:** There is no explicit "not found" indicator in the prototype.  
  Future versions may change this (e.g. return `bool` + output parameter).

---

## `bool hm_contains_key(HashMap* map, const char* key)`
Check if a key exists in the map.

- **Parameters:**
  - `map`: pointer to the HashMap
  - `key`: null-terminated string
- **Returns:** `true` if the key exists, `false` otherwise
- **Notes:** This is a safe way to check for missing keys before calling `hm_get`.

---

## `int hm_get_or_default(HashMap* map, const char* key, int defaultValue)`
Retrieve a value or fall back to a default.

- **Parameters:**
  - `map`: pointer to the HashMap
  - `key`: null-terminated string
  - `defaultValue`: integer returned if the key does not exist
- **Returns:**  
  - The stored value if the key exists  
  - `defaultValue` if not
- **Notes:** Avoids having to manually check with `hm_contains_key`.

---

## `bool hm_delete(HashMap* map, const char* key)`
Remove a key/value pair.

- **Parameters:**
  - `map`: pointer to the HashMap
  - `key`: null-terminated string
- **Returns:** `true` if the key was removed, `false` if not found
- **Notes:** Deleting a non-existent key has no effect.
