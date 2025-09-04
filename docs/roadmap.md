# Project Roadmap

This project is a learning journey. Features will be added step by step.

---

## Current Features
- Insert (`hm_put`)
- Retrieve (`hm_get`)
- Delete (`hm_delete`)
- Rehash on load factor
- Makefile-based build system
- Basic testing program

---

## Planned Improvements
- [ ] Cache hash and key length inside entries
- [ ] Power-of-two capacity with bitmask indexing
- [ ] Cleaner error handling
- [ ] Unit test framework instead of ad-hoc testing

---

## Future Ideas
- [ ] Generic value type (`void*` instead of int)
- [ ] Binary-safe keys (store length + data)
- [ ] Destructor callbacks for memory management
- [ ] Performance benchmarks
- [ ] Documentation generation with Doxygen
- [ ] Cross-platform builds (Windows/macOS)
