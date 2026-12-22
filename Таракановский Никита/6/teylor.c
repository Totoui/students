#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#define MAX_TERMS 1000
#define MAX_DEGREE (2 * MAX_TERMS + 10)
#define EPS_MIN 1e-6
#define PI 3.14159265358979323846
typedef double (*ExactFunction)(double);
typedef int (*DomainFunction)(double);
typedef struct {
    char name[20];
    ExactFunction exact;
    DomainFunction domain;
    double *coeff;
} MathFunction;
double coefficients[16][MAX_DEGREE + 1];
MathFunction functions[16];
double f_sin(double x)   { return sin(x); }
double f_cos(double x)   { return cos(x); }
double f_tan(double x)   { return tan(x); }
double f_sec(double x)   { return 1.0 / cos(x); }
double f_asin(double x)  { return asin(x); }
double f_acos(double x)  { return acos(x); }
double f_atan(double x)  { return atan(x); }
double f_acot(double x)  { return atan2(1.0, x); }
double f_sinh(double x)  { return sinh(x); }
double f_cosh(double x)  { return cosh(x); }
double f_tanh(double x)  { return tanh(x); }
double f_sech(double x)  { return 1.0 / cosh(x); }
double f_asinh(double x) { return asinh(x); }
double f_atanh(double x) { return atanh(x); }
double f_exp(double x)   { return exp(x); }
double f_ln(double x)    { return log1p(x); }
int domain_all(double x) {
    return isfinite(x);
}
int domain_trig(double x) {
    return isfinite(x) && fabs(x) < PI / 2.0;
}
int domain_inverse_unit(double x) {
    return isfinite(x) && fabs(x) <= 1.0;
}
int domain_inverse_open(double x) {
    return isfinite(x) && fabs(x) <= 1.0;
}
int domain_atanh(double x) {
    return isfinite(x) && fabs(x) < 1.0;
}
int domain_asinh(double x) {
    return isfinite(x) && fabs(x) <= 1.0;
}
int domain_ln(double x) {
    return isfinite(x) && x > -1.0 && x <= 1.0;
}
void initializeCoefficients(void) {
    int n, k;
    /* sin(x) */
    coefficients[0][1] = 1.0;
    for (n = 2; n <= MAX_DEGREE; n++) {
        coefficients[0][n] =
            -coefficients[0][n - 2] / (n * (n - 1));
    }
    /* cos(x) */
    coefficients[1][0] = 1.0;
    for (n = 2; n <= MAX_DEGREE; n++) {
        coefficients[1][n] =
            -coefficients[1][n - 2] / (n * (n - 1));
    }
    /* tan(x): y' = 1 + y^2 */
    for (n = 0; n < MAX_DEGREE; n++) {
        double sum = (n == 0) ? 1.0 : 0.0;
        for (k = 0; k <= n; k++) {
            sum += coefficients[2][k] *
                   coefficients[2][n - k];
        }

        coefficients[2][n + 1] = sum / (n + 1);
    }
    /* sec(x): y' = y * tan(x) */
    coefficients[3][0] = 1.0;
    for (n = 0; n < MAX_DEGREE; n++) {
        double sum = 0.0;

        for (k = 0; k <= n; k++) {
            sum += coefficients[3][k] *
                   coefficients[2][n - k];
        }

        coefficients[3][n + 1] = sum / (n + 1);
    }
    /* asin(x) */
    coefficients[4][1] = 1.0;
    for (n = 3; n <= MAX_DEGREE; n += 2) {
        coefficients[4][n] =
            coefficients[4][n - 2] *
            (double)((n - 2) * (n - 2)) /
            ((n - 1) * n);
    }
    /* acos(x) = pi/2 - asin(x) */
    coefficients[5][0] = PI / 2.0;
    for (n = 1; n <= MAX_DEGREE; n++) {
        coefficients[5][n] = -coefficients[4][n];
    }
    /* atan(x) */
    coefficients[6][1] = 1.0;
    for (n = 3; n <= MAX_DEGREE; n += 2) {
        coefficients[6][n] =
            -coefficients[6][n - 2] * (n - 2.0) / n;
    }
    /* acot(x) = pi/2 - atan(x) */
    coefficients[7][0] = PI / 2.0;
    for (n = 1; n <= MAX_DEGREE; n++) {
        coefficients[7][n] = -coefficients[6][n];
    }
    /* sinh(x) */
    coefficients[8][1] = 1.0;
    for (n = 2; n <= MAX_DEGREE; n++) {
        coefficients[8][n] =
            coefficients[8][n - 2] / (n * (n - 1));
    }
    /* cosh(x) */
    coefficients[9][0] = 1.0;
    for (n = 2; n <= MAX_DEGREE; n++) {
        coefficients[9][n] =
            coefficients[9][n - 2] / (n * (n - 1));
    }
    /* tanh(x): y' = 1 - y^2 */
    for (n = 0; n < MAX_DEGREE; n++) {
        double sum = (n == 0) ? 1.0 : 0.0;
        for (k = 0; k <= n; k++) {
            sum -= coefficients[10][k] *
                   coefficients[10][n - k];
        }
        coefficients[10][n + 1] = sum / (n + 1);
    }
    /* sech(x): y' = -sech(x) * tanh(x) */
    coefficients[11][0] = 1.0;
    for (n = 0; n < MAX_DEGREE; n++) {
        double sum = 0.0;
        for (k = 0; k <= n; k++) {
            sum -= coefficients[11][k] *
                   coefficients[10][n - k];
        }
        coefficients[11][n + 1] = sum / (n + 1);
    }
    /* asinh(x) */
    coefficients[12][1] = 1.0;
    for (n = 3; n <= MAX_DEGREE; n += 2) {
        coefficients[12][n] =
            -coefficients[12][n - 2] *
            (double)((n - 2) * (n - 2)) /
            ((n - 1) * n);
    }
    /* atanh(x) */
    for (n = 1; n <= MAX_DEGREE; n += 2) {
        coefficients[13][n] = 1.0 / n;
    }
    /* exp(x) */
    coefficients[14][0] = 1.0;
    for (n = 1; n <= MAX_DEGREE; n++) {
        coefficients[14][n] =
            coefficients[14][n - 1] / n;
    }
    /* ln(1+x) */
    for (n = 1; n <= MAX_DEGREE; n++) {
        coefficients[15][n] =
            (n % 2 == 1 ? 1.0 : -1.0) / n;
    }
}
void initializeFunctions(void) {
    char names[16][20] = {
        "sin", "cos", "tan", "sec",
        "asin", "acos", "atan", "acot",
        "sinh", "cosh", "tanh", "sech",
        "asinh", "atanh", "exp", "ln(1+x)"
    };
    ExactFunction exact[16] = {
        f_sin, f_cos, f_tan, f_sec,
        f_asin, f_acos, f_atan, f_acot,
        f_sinh, f_cosh, f_tanh, f_sech,
        f_asinh, f_atanh, f_exp, f_ln
    };
    DomainFunction domain[16] = {
        domain_all, domain_all, domain_trig, domain_trig,
        domain_inverse_unit, domain_inverse_unit,
        domain_inverse_open, domain_inverse_open,
        domain_all, domain_all, domain_trig, domain_trig,
        domain_asinh, domain_atanh, domain_all, domain_ln
    };
    for (int i = 0; i < 16; i++) {
        strcpy(functions[i].name, names[i]);
        functions[i].exact = exact[i];
        functions[i].domain = domain[i];
        functions[i].coeff = coefficients[i];
    }
}
double calculateSeries(MathFunction *f, double x, int terms) {
    double sum = 0.0;
    double power = 1.0;
    int count = 0;
    for (int n = 0; n <= MAX_DEGREE && count < terms; n++) {
        double coefficient = f->coeff[n];
        if (coefficient != 0.0) {
            sum += coefficient * power;
            count++;
        }
        power *= x;
    }
    return sum;
}
void modeOne(void) {
    int choice, maxTerms;
    double x, epsilon;
    printf("\nВыберите функцию:\n");
    for (int i = 0; i < 16; i++) {
        printf("%2d. %s\n", i + 1, functions[i].name);
    }
    printf("\nНомер функции: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 16) {
        printf("Ошибка выбора функции.\n");
        return;
    }
    MathFunction *f = &functions[choice - 1];
    printf("Введите x: ");
    if (scanf("%lf", &x) != 1 || !isfinite(x)) {
        printf("Некорректное значение x.\n");
        return;
    }
    if (!f->domain(x)) {
        printf("Для этой функции ряд не сходится при данном x.\n");
        return;
    }
    printf("Введите точность epsilon (не меньше 1e-6): ");
    if (scanf("%lf", &epsilon) != 1 ||
        !isfinite(epsilon) || epsilon < EPS_MIN) {
        printf("Некорректная точность.\n");
        return;
    }
    printf("Введите максимальное количество членов (1-1000): ");
    if (scanf("%d", &maxTerms) != 1 ||
        maxTerms < 1 || maxTerms > MAX_TERMS) {
        printf("Некорректное количество членов.\n");
        return;
    }
    double exact = f->exact(x);
    double approximation = 0.0;
    double power = 1.0;
    int count = 0;
    int reached = 0;
    for (int n = 0; n <= MAX_DEGREE && count < maxTerms; n++) {
        if (f->coeff[n] != 0.0) {
            approximation += f->coeff[n] * power;
            count++;
            double difference = fabs(exact - approximation);
            if (difference <= epsilon) {
                reached = 1;
                break;
            }
        }
        power *= x;
    }
    printf("\n----- Результат -----\n");
    printf("Функция: %s\n", f->name);
    printf("Точное значение:       %.12lf\n", exact);
    printf("Приближённое значение: %.12lf\n", approximation);
    printf("Абсолютная погрешность: %.12lf\n",
           fabs(exact - approximation));
    printf("Количество членов: %d\n", count);
    if (reached) {
        printf("Требуемая точность достигнута.\n");
    } else {
        printf("Точность не достигнута за заданное число членов.\n");
    }
}
void modeTwo(void) {
    int choice, maxTerms;
    double x;
    printf("\nВыберите функцию:\n");
    for (int i = 0; i < 16; i++) {
        printf("%2d. %s\n", i + 1, functions[i].name);
    }
    printf("\nНомер функции: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 16) {
        printf("Ошибка выбора функции.\n");
        return;
    }
    MathFunction *f = &functions[choice - 1];
    printf("Введите x: ");
    if (scanf("%lf", &x) != 1 || !isfinite(x)) {
        printf("Некорректное значение x.\n");
        return;
    }
    if (!f->domain(x)) {
        printf("Для этой функции ряд не сходится при данном x.\n");
        return;
    }
    printf("максимальное количество членов (1-25): ");
    if (scanf("%d", &maxTerms) != 1 ||
        maxTerms < 1 || maxTerms > 25) {
        printf("Некорректное количество членов.\n");
        return;
    }
    double exact = f->exact(x);
    printf("\nТочное значение: %.12lf\n\n", exact);
    printf("%-12s %-22s %-22s\n",
           "Члены", "Приближение", "Погрешность");
    for (int i = 1; i <= maxTerms; i++) {
        double approximation = calculateSeries(f, x, i);
        double difference = fabs(exact - approximation);
        printf("%-12d %-22.12lf %-22.12lf\n",
               i, approximation, difference);
    }
}
int main(void) {
    int mode;
    initializeCoefficients();
    initializeFunctions();
    printf("1. Вычисление с заданной точностью\n");
    printf("2. Таблица приближений\n");
    printf("\nВыберите режим: ");
    if (scanf("%d", &mode) != 1) {
        printf("Ошибка ввода.\n");
        return 1;
    }
    switch (mode) {
        case 1:
            modeOne();
            break;
        case 2:
            modeTwo();
            break;
        default:
            printf("Неизвестный режим.\n");
            break;
    }
    return 0;
}