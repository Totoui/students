#include "series.h"
#include <locale.h>
#include <math.h>
#include <stdio.h>

static void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int read_int(int *out) {
    if (scanf("%d", out) != 1) {
        clear_line();
        return 0;
    }
    clear_line();
    return 1;
}

static int read_double(double *out) {
    if (scanf("%lf", out) != 1) {
        clear_line();
        return 0;
    }
    clear_line();
    return 1;
}

static void print_menu(const TaylorFunction *funcs, int count) {
    printf("\nВыберите функцию:\n");
    for (int i = 0; i < count; i++) {
        printf("%d - %s\n", i + 1, funcs[i].name);
    }
    printf("> ");
}

int main(void) {
    setlocale(LC_ALL, "");

    TaylorFunction funcs[4] = {
        {"sin(x)", sin, series_sin},
        {"cos(x)", cos, series_cos},
        {"exp(x)", exp, series_exp},
        {"sh(x)", sinh, series_sinh}
    };

    while (1) {
        printf("\n1 - однократный расчет\n2 - серийный эксперимент\n0 - выход\n> ");
        int mode;
        if (!read_int(&mode)) {
            printf("Нужно число\n");
            continue;
        }
        if (mode == 0) break;
        if (mode != 1 && mode != 2) {
            printf("Нет такого режима\n");
            continue;
        }

        print_menu(funcs, 4);
        int idx;
        if (!read_int(&idx) || idx < 1 || idx > 4) {
            printf("Неверный выбор функции\n");
            continue;
        }
        TaylorFunction item = funcs[idx - 1];

        double x = 0.0;
        printf("Введите x: ");
        if (!read_double(&x)) {
            printf("Некорректное x\n");
            continue;
        }

        if (mode == 1) {
            double eps = 0.0;
            int n = 0;
            printf("Точность (>= 0.000001): ");
            if (!read_double(&eps) || eps < 0.000001) {
                printf("Некорректная точность\n");
                continue;
            }
            printf("Число слагаемых N (1..1000): ");
            if (!read_int(&n) || n < 1 || n > 1000) {
                printf("Некорректное N\n");
                continue;
            }

            int used = 0;
            double est = item.series_fn(x, n, &used, eps, 1);
            double ref = item.ref_fn(x);
            double diff = est - ref;

            printf("Эталон: %.10f\n", ref);
            printf("Оценка: %.10f\n", est);
            printf("Разница: %.10e\n", diff);
            printf("Слагаемых: %d\n", used);
        } else {
            int n_max = 0;
            printf("NMax (1..25): ");
            if (!read_int(&n_max) || n_max < 1 || n_max > 25) {
                printf("Некорректное NMax\n");
                continue;
            }

            double ref = item.ref_fn(x);
            printf("Эталон: %.10f\n", ref);
            printf("%-9s | %-13s | %-16s\n", "Слагаемых", "Оценка", "Разница");
            for (int k = 1; k <= n_max; k++) {
                int used = 0;
                double est = item.series_fn(x, k, &used, 0.0, 0);
                double diff = est - ref;
                printf("%9d | %13.8f | %+.8e\n", k, est, diff);
            }
        }
    }

    return 0;
}
