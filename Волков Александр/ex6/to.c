#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_N 1000
#define MIN_EPS 1e-6

/* ===================== Taylor series ===================== */

double taylor_sin(double x, int n) {
    if (n < 1) return 0.0;
    double sum = 0.0;
    double term = x;          // first term (k=0)
    sum = term;
    for (int k = 1; k < n; k++) {
        term *= -x * x / ((2.0 * k) * (2.0 * k + 1.0));
        sum += term;
    }
    return sum;
}

double taylor_cos(double x, int n) {
    if (n < 1) return 0.0;
    double sum = 1.0;         // first term (k=0)
    double term = 1.0;
    for (int k = 1; k < n; k++) {
        term *= -x * x / ((2.0 * k - 1.0) * (2.0 * k));
        sum += term;
    }
    return sum;
}

double taylor_exp(double x, int n) {
    if (n < 1) return 0.0;
    double sum = 1.0;         // k=0
    double term = 1.0;
    for (int k = 1; k < n; k++) {
        term *= x / k;
        sum += term;
    }
    return sum;
}

double taylor_arctan(double x, int n) {
    if (n < 1) return 0.0;
    // |x| > 1 – series converges poorly / diverges, but we compute as is
    double sum = 0.0;
    double term = x;          // k=0
    sum = term;
    for (int k = 1; k < n; k++) {
        term *= -x * x * (2.0 * k - 1.0) / (2.0 * k + 1.0);
        sum += term;
    }
    return sum;
}

/* ===================== Function variants ===================== */

typedef struct {
    const char *name;
    double (*reference)(double);     // reference from math.h
    double (*taylor)(double, int);   // our series
} FuncVariant;

FuncVariant variants[] = {
    {"sin(x)",     sin,     taylor_sin},
    {"cos(x)",     cos,     taylor_cos},
    {"exp(x)",     exp,     taylor_exp},
    {"arctan(x)",  atan,    taylor_arctan}
};

const int NUM_VARIANTS = sizeof(variants) / sizeof(variants[0]);

/* ===================== Mode 1 ===================== */

void mode1(void) {
    int choice;
    double x, eps;
    int N;

    printf("\n=== Mode 1: single calculation ===\n");
    printf("Select function:\n");
    for (int i = 0; i < NUM_VARIANTS; i++) {
        printf("  %d. %s\n", i + 1, variants[i].name);
    }
    printf("Your choice (1-%d): ", NUM_VARIANTS);
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > NUM_VARIANTS) {
        printf("Invalid choice\n");
        return;
    }
    choice--;   // 0-based

    printf("Enter x: ");
    if (scanf("%lf", &x) != 1) {
        printf("Invalid input for x\n");
        return;
    }

    printf("Enter precision eps (>= %.6f): ", MIN_EPS);
    if (scanf("%lf", &eps) != 1 || eps < MIN_EPS) {
        printf("eps is too small or invalid\n");
        return;
    }

    printf("Enter maximum number of terms N (1..%d): ", MAX_N);
    if (scanf("%d", &N) != 1 || N < 1 || N > MAX_N) {
        printf("N is out of allowed range\n");
        return;
    }

    // Reference value
    double ref = variants[choice].reference(x);

    // Compute series with precision control
    double approx = 0.0;
    int used = 0;
    double prev = 0.0;

    for (int n = 1; n <= N; n++) {
        approx = variants[choice].taylor(x, n);
        used = n;

        // Stop by precision (difference between two consecutive approximations)
        if (n > 1 && fabs(approx - prev) < eps) {
            break;
        }
        prev = approx;
    }

    printf("\n----- Results -----\n");
    printf("Function:           %s\n", variants[choice].name);
    printf("x =                 %.10f\n", x);
    printf("Reference value:    %.15f\n", ref);
    printf("Approximation:      %.15f\n", approx);
    printf("Difference:         %.15e\n", fabs(ref - approx));
    printf("Terms used:         %d (of %d)\n", used, N);
}

/* ===================== main ===================== */

int main(void) {
    int mode;

    printf("Program for calculating functions using Taylor series\n");
    printf("1 - single calculation (Mode 1)\n");
    printf("0 - exit\n");
    printf("Select mode: ");
    if (scanf("%d", &mode) != 1) return 1;

    if (mode == 1) {
        mode1();
    } else {
        printf("Exit\n");
    }

    return 0;
}