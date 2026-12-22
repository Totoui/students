#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#define PI 3.14159265358979323846

typedef void (*funcPointer)(double, double, double, int);

void exponenta(double x, double n, double znakov, int mode) {
    if (mode == 1) {
        double res = 0;
        double mul = 1; //1!
        double checker = pow(10, znakov);
        int operations = 0;
        double res_tmp = 0;
        int i = 0;
        while (i < n) {
            res_tmp = res;
            if (i == 0) {
                res += 1;
            }
            else {
                res += pow(x, i) / mul;
                mul *= (i + 1);
            }
            operations++;
            i++;
            if (i > 1 && round(res * checker) == round(res_tmp * checker)) {
                break;
            }
        }
        printf("Эталонное значение: %lf\nОценочное значение: %lf\nРазница меду значениями: %lf\nКоличество операций: %i\n", exp(x), res, fabs(exp(x) - res), operations);
    }
    else {
        double res = 0;
        double mul = 1; //1!
        int operations = 0;
        int i = 0;
        while (i < n) {
            if (i == 0) {
                res += 1;
            }
            else {
                res += pow(x, i) / mul;
                mul *= (i + 1);
            }
            operations++;
            i++;
            printf("%lf\t%lf\t%i\n", res, fabs(exp(x) - res), operations);
        }
    }
}

void cosinus(double x, double n, double znakov, int mode) {
    if (mode == 1) {
        double res = 0;
        double mul = 2; //2!
        double checker = pow(10, znakov);
        double res_tmp = 0;
        int operations = 0;
        int i = 0;
        while (i < n) {
            res_tmp = res;
            if (i == 0) {
                res += 1;
            }
            else {
                res += pow(-1, i) * pow(x, 2 * i) / mul;
                mul *= (2 * i + 1) * (2 * i + 2);
            }
            operations++;
            i++;
            if (i > 1 && round(res * checker) == round(res_tmp * checker)) {
                break;
            }
        }
        printf("Эталонное значение: %lf\nОценочное значение: %lf\nРазница меду значениями: %lf\nКоличество операций: %i\n", cos(x), res, fabs(cos(x) - res), operations);
    }
    else {
        double res = 0;
        double mul = 2; //2!
        int operations = 0;
        int i = 0;
        while (i < n) {
            if (i == 0) {
                res += 1;
            }
            else {
                res += pow(-1, i) * pow(x, 2 * i) / mul;
                mul *= (2 * i + 1) * (2 * i + 2);
            }
            operations++;
            i++;
            printf("%lf\t%lf\t%i\n", res, fabs(cos(x) - res), operations);
        }
    }
}

void sinus(double x, double n, double znakov, int mode) {
    if (mode == 1) {
        double res = 0;
        double mul = 6; //3!
        double checker = pow(10, znakov);
        double res_tmp = 0;
        int operations = 0;
        int i = 0;
        while (i < n) {
            res_tmp = res;
            if (i == 0) {
                res += x;
            }
            else {
                res += pow(-1, i) * pow(x, 2 * i + 1) / mul;
                mul *= (2 * i + 2) * (2 * i + 3);
            }
            operations++;
            i++;
            if (i > 1 && round(res * checker) == round(res_tmp * checker)) {
                break;
            }
        }
        printf("Эталонное значение: %lf\nОценочное значение: %lf\nРазница меду значениями: %lf\nКоличество операций: %i\n", sin(x), res, fabs(sin(x) - res), operations);
    }
    else {
        double res = 0;
        double mul = 6; //3!
        int operations = 0;
        int i = 0;
        while (i < n) {
            if (i == 0) {
                res += x;
            }
            else {
                res += pow(-1, i) * pow(x, 2 * i + 1) / mul;
                mul *= (2 * i + 2) * (2 * i + 3);
            }
            operations++;
            i++;
            printf("%lf\t%lf\t%i\n", res, fabs(sin(x) - res), operations);
        }
    }
}


void arccatangens(double x, double n, double znakov, int mode) {
    if (mode == 1) {
        double res = PI / 2;
        double checker = pow(10, znakov);
        double res_tmp = 0;
        int operations = 0;
        int i = 0;
        while (i < n) {
            res_tmp = res;
            if (i == 0) {
                res += x;
            }
            else {
                res += pow(-1, i) * pow(x, 2 * i + 1) / (2 * i + 1);
            }
            operations++;
            i++;
            if (i > 1 && round(res * checker) == round(res_tmp * checker)) {
                break;
            }
        }
        printf("Эталонное значение: %lf\nОценочное значение: %lf\nРазница меду значениями: %lf\nКоличество операций: %i\n", PI / 2 - atan(x), res, fabs(PI / 2 - atan(x) - res), operations);
    }
    else {
        double res = 0;
        int operations = 0;
        int i = 0;
        while (i < n) {
            if (i == 0) {
                res += x;
            }
            else {
                res += pow(-1, i) * pow(x, 2 * i + 1) / (2 * i + 1);
            }
            operations++;
            i++;
            printf("%lf\t%lf\t%i\n", res, fabs(atan(x) - res), operations);
        }
    }
}

int main(void)
{
    setlocale(LC_ALL, "Russian");
    int mode = 0;
    printf("Выберите режим работы: \n1. Вычисление значения фунции в точке \n2. Серийный эксперимент в точке\n");
    scanf("%i", &mode);

    int func = 0;
    printf("Выберите вид функции:\n1. exp\n2. sin\n3. cos\n4. arcctg при |x| <= 1\n");
    scanf("%i", &func);

    funcPointer selected_func = NULL;
    if (func == 1) {
        selected_func = exponenta;
    }
    else if (func == 2) {
        selected_func = sinus;
    }
    else if (func == 3) {
        selected_func = cosinus;
    }
    else if (func == 4) {
        selected_func = arccatangens;
    }
    else {
        return 0;
    }

    double znakov = 0;
    double x = 0;
    double n = 0;
    printf("Выберите точку: \n");
    scanf("%lf", &x);

    if (mode == 1) {
        printf("Выберите точность от 1 до 6 знаков после запятой: ");
        scanf("%lf", &znakov);
        if (fabs(znakov) > 6) {
            return 0;
        }
        printf("\n");
        printf("Выберите количество операций: ");
        scanf("%lf", &n);

        if (func == 4 && fabs(x) > 1) {
            return 0;
        }
        selected_func(x, n, znakov, mode);
    }
    else {
        printf("Выберите количество операций: ");
        scanf("%lf", &n);

        selected_func(x, n, znakov, mode);
    }
}
