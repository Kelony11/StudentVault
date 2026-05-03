/**
 * HW6: Mini Database System - Display Implementation
 * 
 * Complete all TODO sections below.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "search.h"
#include "display.h"

/* ============================================================
 * Display Functions
 * ============================================================ */

void db_print_record(const StudentRecord *record) {
    if (record == NULL) {
        return;
    }

    printf("ID: %d, Name: %s, Major: %s, GPA: %.2f, Credits: %d\n",
           record->id, record->name, record->major,
           record->gpa, record->credits);
}

void db_print_all(const Database *db) {
    const StudentRecord *curr;

    if (db == NULL) {
        printf("Database is NULL.\n");
        return;
    }

    printf("All Students (%d):\n", db->count);
    curr = db->head;
    while (curr != NULL) {
        db_print_record(curr);
        curr = curr->next;
    }
}

void search_print(const SearchResult *result) {
    int i;

    if (result == NULL) {
        printf("No results.\n");
        return;
    }

    printf("Search Results (%d):\n", result->count);
    for (i = 0; i < result->count; i++) {
        db_print_record(result->results[i]);
    }
}

void db_print_summary(const Database *db) {
    const StudentRecord *curr;
    float total_gpa = 0.0f;
    int a_count = 0;
    int b_count = 0;
    int c_count = 0;
    int below_c_count = 0;
    char majors[MAX_RECORDS][MAX_MAJOR];
    int major_counts[MAX_RECORDS];
    int major_total = 0;
    int i;

    if (db == NULL) {
        printf("Database is NULL.\n");
        return;
    }

    curr = db->head;
    while (curr != NULL) {
        total_gpa += curr->gpa;

        if (curr->gpa >= 3.5f) {
            a_count++;
        } else if (curr->gpa >= 3.0f) {
            b_count++;
        } else if (curr->gpa >= 2.0f) {
            c_count++;
        } else {
            below_c_count++;
        }

        for (i = 0; i < major_total; i++) {
            if (strcmp(majors[i], curr->major) == 0) {
                major_counts[i]++;
                break;
            }
        }
        if (i == major_total && major_total < MAX_RECORDS) {
            strncpy(majors[major_total], curr->major, MAX_MAJOR - 1);
            majors[major_total][MAX_MAJOR - 1] = '\0';
            major_counts[major_total] = 1;
            major_total++;
        }

        curr = curr->next;
    }

    printf("Database Summary:\n");
    printf("Total students: %d\n", db->count);
    if (db->count > 0) {
        printf("Average GPA: %.2f\n", total_gpa / db->count);
    } else {
        printf("Average GPA: 0.00\n");
    }

    printf("A (3.5+): %d students\n", a_count);
    printf("B (3.0-3.49): %d students\n", b_count);
    printf("C (2.0-2.99): %d students\n", c_count);
    printf("Below C (<2.0): %d students\n", below_c_count);

    printf("Students per major:\n");
    for (i = 0; i < major_total; i++) {
        printf("%s: %d\n", majors[i], major_counts[i]);
    }
}
