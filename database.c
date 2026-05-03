/**
 * HW6: Mini Database System - Database Implementation
 * 
 * Complete all TODO sections below.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"

/* ============================================================
 * Database Management
 * ============================================================ */

Database* db_create(const char *filename) {
    Database *db;

    if (filename == NULL) {
        return NULL;
    }

    db = malloc(sizeof(Database));
    if (db == NULL) {
        return NULL;
    }

    db->head = NULL;
    db->count = 0;
    strncpy(db->filename, filename, sizeof(db->filename) - 1);
    db->filename[sizeof(db->filename) - 1] = '\0';
    db->modified = 0;

    return db;
}

void db_destroy(Database *db) {
    StudentRecord *curr;
    StudentRecord *next;

    if (db == NULL) {
        return;
    }

    curr = db->head;
    while (curr != NULL) {
        next = curr->next;
        free(curr);
        curr = next;
    }

    free(db);
}

int db_save(Database *db) {
    FILE *fp;
    StudentRecord *curr;
    int count;

    if (db == NULL) {
        return -1;
    }

    fp = fopen(db->filename, "wb");
    if (fp == NULL) {
        return -1;
    }

    count = db->count;
    if (fwrite(&count, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return -1;
    }

    curr = db->head;
    while (curr != NULL) {
        if (fwrite(&curr->id, sizeof(int), 1, fp) != 1 ||
            fwrite(curr->name, sizeof(char), MAX_NAME, fp) != MAX_NAME ||
            fwrite(curr->major, sizeof(char), MAX_MAJOR, fp) != MAX_MAJOR ||
            fwrite(&curr->gpa, sizeof(float), 1, fp) != 1 ||
            fwrite(&curr->credits, sizeof(int), 1, fp) != 1) {
            fclose(fp);
            return -1;
        }
        curr = curr->next;
    }

    fclose(fp);
    db->modified = 0;
    return 0;
}

int db_load(Database *db) {
    FILE *fp;
    int file_count;
    int loaded = 0;
    StudentRecord *curr;
    StudentRecord *next;
    StudentRecord *tail = NULL;

    if (db == NULL) {
        return -1;
    }

    fp = fopen(db->filename, "rb");
    if (fp == NULL) {
        return -1;
    }

    curr = db->head;
    while (curr != NULL) {
        next = curr->next;
        free(curr);
        curr = next;
    }
    db->head = NULL;
    db->count = 0;

    if (fread(&file_count, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return -1;
    }

    if (file_count < 0 || file_count > MAX_RECORDS) {
        fclose(fp);
        return -1;
    }

    while (loaded < file_count) {
        StudentRecord *node = malloc(sizeof(StudentRecord));
        if (node == NULL) {
            fclose(fp);
            return -1;
        }

        if (fread(&node->id, sizeof(int), 1, fp) != 1 ||
            fread(node->name, sizeof(char), MAX_NAME, fp) != MAX_NAME ||
            fread(node->major, sizeof(char), MAX_MAJOR, fp) != MAX_MAJOR ||
            fread(&node->gpa, sizeof(float), 1, fp) != 1 ||
            fread(&node->credits, sizeof(int), 1, fp) != 1) {
            free(node);
            fclose(fp);
            return -1;
        }

        node->name[MAX_NAME - 1] = '\0';
        node->major[MAX_MAJOR - 1] = '\0';
        node->next = NULL;

        if (db->head == NULL) {
            db->head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        loaded++;
    }

    db->count = loaded;
    db->modified = 0;
    fclose(fp);
    return loaded;
}

int db_count(const Database *db) {
    if (db == NULL) {
        return 0;
    }

    return db->count;
}


/* ============================================================
 * CRUD Operations
 * ============================================================ */

int db_add(Database *db, int id, const char *name,
           const char *major, float gpa, int credits) {
    StudentRecord *node;
    StudentRecord *curr;

    if (db == NULL || name == NULL || major == NULL) {
        return -1;
    }
    if (db->count >= MAX_RECORDS || gpa < 0.0f || gpa > 4.0f || credits < 0) {
        return -1;
    }

    curr = db->head;
    while (curr != NULL) {
        if (curr->id == id) {
            return -1;
        }
        curr = curr->next;
    }

    node = malloc(sizeof(StudentRecord));
    if (node == NULL) {
        return -1;
    }

    node->id = id;
    strncpy(node->name, name, MAX_NAME - 1);
    node->name[MAX_NAME - 1] = '\0';
    strncpy(node->major, major, MAX_MAJOR - 1);
    node->major[MAX_MAJOR - 1] = '\0';
    node->gpa = gpa;
    node->credits = credits;
    node->next = NULL;

    if (db->head == NULL) {
        db->head = node;
    } else {
        curr = db->head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = node;
    }

    db->count++;
    db->modified = 1;
    return 0;
}

StudentRecord* db_get(Database *db, int id) {
    StudentRecord *curr;

    if (db == NULL) {
        return NULL;
    }

    curr = db->head;
    while (curr != NULL) {
        if (curr->id == id) {
            return curr;
        }
        curr = curr->next;
    }

    return NULL;
}

int db_update(Database *db, int id, const char *name,
              const char *major, float gpa, int credits) {
    StudentRecord *record;

    if (db == NULL) {
        return -1;
    }

    record = db_get(db, id);
    if (record == NULL) {
        return -1;
    }

    if (name != NULL) {
        strncpy(record->name, name, MAX_NAME - 1);
        record->name[MAX_NAME - 1] = '\0';
    }
    if (major != NULL) {
        strncpy(record->major, major, MAX_MAJOR - 1);
        record->major[MAX_MAJOR - 1] = '\0';
    }
    if (gpa >= 0.0f && gpa <= 4.0f) {
        record->gpa = gpa;
    }
    if (credits >= 0) {
        record->credits = credits;
    }

    db->modified = 1;
    return 0;
}

int db_delete(Database *db, int id) {
    StudentRecord *curr;
    StudentRecord *prev;

    if (db == NULL) {
        return -1;
    }

    prev = NULL;
    curr = db->head;

    while (curr != NULL) {
        if (curr->id == id) {
            if (prev == NULL) {
                db->head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            db->count--;
            db->modified = 1;
            return 0;
        }
        prev = curr;
        curr = curr->next;
    }

    return -1;
}


/* ============================================================
 * Sorting
 * ============================================================ */

/* Helper: Compare two records based on criteria */
static int compare_records(StudentRecord *a, StudentRecord *b, SortCriteria criteria) {
    if (a == NULL || b == NULL) {
        return 0;
    }

    switch (criteria) {
        case SORT_BY_ID:
            return (a->id > b->id) - (a->id < b->id);
        case SORT_BY_NAME:
            return strcmp(a->name, b->name);
        case SORT_BY_GPA:
            if (a->gpa < b->gpa) {
                return -1;
            }
            if (a->gpa > b->gpa) {
                return 1;
            }
            return 0;
        case SORT_BY_CREDITS:
            return (a->credits > b->credits) - (a->credits < b->credits);
        default:
            return 0;
    }
}

void db_sort(Database *db, SortCriteria criteria) {
    StudentRecord *sorted = NULL;
    StudentRecord *curr;

    if (db == NULL || db->head == NULL || db->head->next == NULL) {
        return;
    }

    curr = db->head;
    while (curr != NULL) {
        StudentRecord *next = curr->next;

        if (sorted == NULL || compare_records(curr, sorted, criteria) < 0) {
            curr->next = sorted;
            sorted = curr;
        } else {
            StudentRecord *scan = sorted;
            while (scan->next != NULL &&
                   compare_records(scan->next, curr, criteria) <= 0) {
                scan = scan->next;
            }
            curr->next = scan->next;
            scan->next = curr;
        }

        curr = next;
    }

    db->head = sorted;
    db->modified = 1;
}
