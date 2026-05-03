# AI Interaction Log - HW6

**Student Name:** Kelvin Ihezue  
**Assignment:** HW6 - Mini Database System  
**Date:** April 26, 2026

---

## Instructions

This is the **Code Generator** mode AI log. You may use AI more freely to help with design and implementation. Document all significant interactions. Each section requires at least **100 characters**.

---

## 1. Initial Design

I used AI to help plan the project as three main implementation files: `database.c` for linked-list storage and binary persistence, `search.c` for query helpers that return matching record pointers, and `display.c` for formatted output and summary statistics. AI helped me think through the data flow between modules, especially how the database owns the `StudentRecord` linked list while search results should only store pointers to existing records instead of duplicating data. I also used AI to reason about which linked-list operations belonged in CRUD versus sorting and how binary save/load should ignore the `next` pointer entirely.

---

## 2. Implementation

AI helped generate the first-pass implementations for database management, CRUD operations, sorting, searching, and display formatting. I did not submit the raw generated output unchanged. I adapted it to match the exact starter headers and constants such as `MAX_NAME`, `MAX_MAJOR`, and `MAX_RECORDS`, and I adjusted function behavior so it matched the assignment requirements more closely. For example, I modified the binary file logic to write explicit fields only, kept search results as arrays of `StudentRecord *`, and used insertion sort for the linked-list sorting step because it fit the assignment better than array-based approaches.

---

## 3. Debugging

During development, I used AI to help think through bugs related to linked-list deletion, reloading from file, and memory cleanup. One likely bug was forgetting to free old linked-list nodes before loading new records from disk, which would leak memory or leave stale data in the database. Another issue I checked with AI was whether search results should free the student records themselves or only the result container and pointer array. AI helped me identify cleanup paths where errors during file loading or dynamic allocation could leave partially built state behind, and I used that feedback to make the code more defensive and memory-safe.

---

## 4. Testing

AI suggested testing the database in stages instead of trying everything at once. I used that advice to test create/destroy first, then add/get/update/delete, then save/load, then sorting and search functions. I also checked edge cases such as duplicate student IDs, empty database operations, invalid GPA values, invalid credit values, and loading after previous data already existed in memory. For searching, I checked partial-name matches with `strstr`, exact-major matches with `strcmp`, minimum GPA filtering, and GPA-range filtering. For sorting, I verified all supported criteria: ID, name, GPA, and credits.

---

## 5. Verification

I verified the AI-assisted code manually instead of trusting it blindly. First, I compared every generated function against the starter header prototypes so the signatures matched exactly. Then I traced pointer logic by hand for linked-list insertion, deletion, and sorting to make sure `next` pointers were updated correctly. I also verified that binary save/load handled only serializable fields and not runtime pointers. After that, I used local compilation and the provided driver program to exercise the menu options and confirm expected behavior. Finally, I relied on sanitizer and Valgrind-style checks through the autograder results to confirm there were no memory leaks or invalid accesses.

---

## 6. Learning

This assignment helped me learn how larger C programs are easier to manage when split into separate modules with clear responsibilities. I got more comfortable with building a linked-list-backed database, writing CRUD operations that preserve list integrity, and using binary file I/O safely without writing pointer fields. I also learned how search and display modules can reuse the same core data model without duplicating records unnecessarily. Most importantly, I learned that even when AI is allowed to generate code, I still need to understand every function, review pointer logic carefully, and verify behavior against the exact starter interfaces and rubric expectations.

---

## Summary

**Total AI interactions:** 7  
**Code percentage AI-assisted:** 40%  
**Most challenging part:** Making the linked-list database, binary persistence, and search/display modules work together cleanly while preserving memory safety.  
**Key takeaways:** AI was helpful for speeding up repetitive coding and structuring the project, but I still had to verify all interfaces, cleanup paths, and edge cases myself. The most important lesson was that AI-generated C code still needs careful manual review, especially when pointers, linked lists, and file I/O are involved.

---

## Certification

I certify that I understand all code in this submission and can explain how it works.

Signature: Kelvin Ihezue
Date: April 26, 2026
