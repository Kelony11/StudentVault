/**
 * HW6: Mini Database System - Search Implementation
 * 
 * Complete all TODO sections below.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "search.h"

/* ============================================================
 * Search Result Management
 * ============================================================ */

SearchResult* search_create(int capacity) {
    SearchResult *result;

    if (capacity <= 0) {
        capacity = 1;
    }

    result = malloc(sizeof(SearchResult));
    if (result == NULL) {
        return NULL;
    }

    result->results = malloc((size_t)capacity * sizeof(StudentRecord *));
    if (result->results == NULL) {
        free(result);
        return NULL;
    }

    result->count = 0;
    result->capacity = capacity;
    return result;
}

void search_destroy(SearchResult *result) {
    if (result == NULL) {
        return;
    }

    free(result->results);
    free(result);
}

/* Helper: Add a record to search result */
static int search_add(SearchResult *result, StudentRecord *record) {
    StudentRecord **new_results;
    int new_capacity;

    if (result == NULL || record == NULL) {
        return -1;
    }

    if (result->count >= result->capacity) {
        new_capacity = result->capacity * 2;
        if (new_capacity <= result->capacity) {
            new_capacity = result->capacity + 1;
        }

        new_results = realloc(result->results,
                              (size_t)new_capacity * sizeof(StudentRecord *));
        if (new_results == NULL) {
            return -1;
        }

        result->results = new_results;
        result->capacity = new_capacity;
    }

    result->results[result->count] = record;
    result->count++;
    return 0;
}


/* ============================================================
 * Search Functions
 * ============================================================ */

SearchResult* db_search_by_name(Database *db, const char *name) {
    SearchResult *result;
    StudentRecord *curr;

    if (db == NULL || name == NULL) {
        return NULL;
    }

    result = search_create(db->count > 0 ? db->count : 1);
    if (result == NULL) {
        return NULL;
    }

    curr = db->head;
    while (curr != NULL) {
        if (strstr(curr->name, name) != NULL) {
            if (search_add(result, curr) != 0) {
                search_destroy(result);
                return NULL;
            }
        }
        curr = curr->next;
    }

    return result;
}

SearchResult* db_search_by_major(Database *db, const char *major) {
    SearchResult *result;
    StudentRecord *curr;

    if (db == NULL || major == NULL) {
        return NULL;
    }

    result = search_create(db->count > 0 ? db->count : 1);
    if (result == NULL) {
        return NULL;
    }

    curr = db->head;
    while (curr != NULL) {
        if (strcmp(curr->major, major) == 0) {
            if (search_add(result, curr) != 0) {
                search_destroy(result);
                return NULL;
            }
        }
        curr = curr->next;
    }

    return result;
}

SearchResult* db_search_by_min_gpa(Database *db, float min_gpa) {
    SearchResult *result;
    StudentRecord *curr;

    if (db == NULL) {
        return NULL;
    }

    result = search_create(db->count > 0 ? db->count : 1);
    if (result == NULL) {
        return NULL;
    }

    curr = db->head;
    while (curr != NULL) {
        if (curr->gpa >= min_gpa) {
            if (search_add(result, curr) != 0) {
                search_destroy(result);
                return NULL;
            }
        }
        curr = curr->next;
    }

    return result;
}

SearchResult* db_search_by_gpa_range(Database *db, float min_gpa, float max_gpa) {
    SearchResult *result;
    StudentRecord *curr;

    if (db == NULL) {
        return NULL;
    }

    result = search_create(db->count > 0 ? db->count : 1);
    if (result == NULL) {
        return NULL;
    }

    curr = db->head;
    while (curr != NULL) {
        if (curr->gpa >= min_gpa && curr->gpa <= max_gpa) {
            if (search_add(result, curr) != 0) {
                search_destroy(result);
                return NULL;
            }
        }
        curr = curr->next;
    }

    return result;
}
