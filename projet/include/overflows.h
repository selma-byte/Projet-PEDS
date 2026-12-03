#ifndef OVERFLOWS_H
#define OVERFLOWS_H

#include <stddef.h>

/* 1. Caractère et chaîne de caractère */
void test_string_overflow(const char *input, char *report, size_t report_size);

/* 2. Entiers, réel ou double */
void test_numeric_overflow(long long int_val, double dbl_val, char *report, size_t report_size);

/* 3. Tableau et matrices */
void test_array_matrix_overflow(int index_1d, int row, int col, int value, char *report, size_t report_size);

/* 4. Listes et piles (Stack) */
void test_stack_list_overflow(int max_nodes_or_depth, char *report, size_t report_size);

/* 5. Mémoires (RAM / Heap & Disque / Flash) */
void test_ram_heap_overflow(size_t mb_to_allocate, char *report, size_t report_size);
void test_storage_overflow(size_t kb_to_write, char *report, size_t report_size);

#endif
