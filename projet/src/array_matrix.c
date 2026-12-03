#include "../include/overflows.h"
#include <stdio.h>

#define ARR_SIZE 5
#define ROWS 3
#define COLS 3

void test_array_matrix_overflow(int index_1d, int row, int col, int value, char *report, size_t report_size) {
    int arr[ARR_SIZE] = {10, 20, 30, 40, 50};
    int mat[ROWS][COLS] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int arr_oob = (index_1d < 0 || index_1d >= ARR_SIZE) ? 1 : 0;
    int mat_oob = (row < 0 || row >= ROWS || col < 0 || col >= COLS) ? 1 : 0;

    char arr_msg[160];
    char mat_msg[160];

    if (!arr_oob) {
        arr[index_1d] = value;
        snprintf(arr_msg, sizeof(arr_msg), "Tableau 1D [0..%d]: acces valide arr[%d] = %d (adresse %p)",
                 ARR_SIZE - 1, index_1d, arr[index_1d], (void *)&arr[index_1d]);
    } else {
        snprintf(arr_msg, sizeof(arr_msg), "DEPASSEMENT TABLEAU 1D ! Indice %d hors [0..%d] (adresse cible %p)",
                 index_1d, ARR_SIZE - 1, (void *)(arr + index_1d));
    }

    if (!mat_oob) {
        mat[row][col] = value;
        snprintf(mat_msg, sizeof(mat_msg), "Matrice [%dx%d]: acces valide mat[%d][%d] = %d (adresse %p)",
                 ROWS, COLS, row, col, mat[row][col], (void *)&mat[row][col]);
    } else {
        snprintf(mat_msg, sizeof(mat_msg), "DEPASSEMENT MATRICE ! Coordonnees (%d, %d) hors limites [0..%d, 0..%d]",
                 row, col, ROWS - 1, COLS - 1);
    }

    snprintf(
        report,
        report_size,
        "[3. TABLEAU ET MATRICES]\r\n"
        "%s\r\n"
        "%s\r\n"
        "Statut global            : %s\r\n",
        arr_msg,
        mat_msg,
        (arr_oob || mat_oob) ? "HORS LIMITES DETECTE !" : "TOUT EST DANS LES LIMITES"
    );
}
