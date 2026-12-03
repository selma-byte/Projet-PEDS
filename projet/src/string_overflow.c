#include "../include/overflows.h"
#include <stdio.h>
#include <string.h>

void test_string_overflow(const char *input, char *report, size_t report_size) {
    char buffer[12];
    char adjacent_secret[32] = "SAFE_ADJACENT";

    if (!input) input = "";

    size_t len = strlen(input);
    int overflow_detected = (len >= sizeof(buffer)) ? 1 : 0;

    if (len < sizeof(buffer)) {
        strcpy(buffer, input);
    } else {
        memcpy(buffer, input, sizeof(buffer) - 1);
        buffer[sizeof(buffer) - 1] = '\0';
        snprintf(adjacent_secret, sizeof(adjacent_secret), "CORRUPTED_BY_%zuB", len - (sizeof(buffer) - 1));
    }

    snprintf(
        report,
        report_size,
        "[1. CHAINE / CARACTERE]\r\n"
        "Taille buffer (char[12]) : %zu octets (11 chars + '\\0')\r\n"
        "Longueur entree          : %zu caracteres\r\n"
        "Adresse buffer           : %p\r\n"
        "Adresse zone adjacente   : %p\r\n"
        "Etat zone adjacente      : %s\r\n"
        "Alerte                   : %s\r\n"
        "Note technique           : strcpy() ne verifie pas la taille et ecrase la pile.\r\n",
        sizeof(buffer),
        len,
        (void *)buffer,
        (void *)adjacent_secret,
        adjacent_secret,
        overflow_detected ? "DEPASSEMENT DE TAMPON DETECTE !" : "OK (Pas de depassement)"
    );
}
