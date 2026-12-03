#include "../include/overflows.h"
#include <stdio.h>
#include <limits.h>
#include <float.h>
#include <math.h>

void test_numeric_overflow(long long int_val, double dbl_val, char *report, size_t report_size) {
    int char_overflow = (int_val < SCHAR_MIN || int_val > SCHAR_MAX) ? 1 : 0;
    int int_overflow  = (int_val < INT_MIN   || int_val > INT_MAX)   ? 1 : 0;

    signed char wrapped_char = (signed char)int_val;
    int wrapped_int          = (int)int_val;

    double dbl_product = dbl_val * 1e200;
    int dbl_overflow   = (!isfinite(dbl_product)) ? 1 : 0;

    snprintf(
        report,
        report_size,
        "[2. ENTIERS, REEL OU DOUBLE]\r\n"
        "Valeur entiere saisie    : %lld\r\n"
        "signed char [%d..%d]   : %d %s\r\n"
        "int [%d..%d] : %d %s\r\n"
        "Valeur double saisie     : %.6g\r\n"
        "Test double (x 1e200)    : %.6g -> %s\r\n",
        int_val,
        SCHAR_MIN, SCHAR_MAX, (int)wrapped_char,
        char_overflow ? "[DEPASSEMENT signed char]" : "[OK]",
        INT_MIN, INT_MAX, wrapped_int,
        int_overflow ? "[DEPASSEMENT int]" : "[OK]",
        dbl_val,
        dbl_product,
        dbl_overflow ? "DEPASSEMENT DOUBLE (INF / OVERFLOW) !" : "OK (Dans les limites)"
    );
}
