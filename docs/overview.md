# Project Overview

This project is a simple **HashMap implementation in C**.  
The primary goal is to better understand low-level programming concepts such as:

- Dynamic memory management
- Hash functions
- Collision handling with chaining (linked lists)
- Rehashing and load factors
- Organizing a project with Makefiles and Git

## Design

- **HashMap** is implemented with an array of buckets.
- Each bucket contains a **linked list** of entries.
- **Keys** are `char*` strings (null-terminated).
- **Values** are `int32_t` (integer-only in the current version).
- **Collisions** are resolved with chaining (linked list nodes).
- **Rehashing** doubles the capacity when the load factor is exceeded.

## Goals

This is not meant to be a production-ready library.  
Instead, it’s a **learning project** to explore how hash maps work under the hood.
