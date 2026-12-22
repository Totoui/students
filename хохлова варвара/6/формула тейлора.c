
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_N 1000
#define MIN_EPS 0.000001

typedef double (*term_func)(int, double);
typedef double (*error_func)(int, double);
typedef double (*ref_func)(double);


// sin(x) = x - x^3/3! + x^5/5! - ...
double sin_term(int k, double x)
{
    double a = x;
    for (int i = 1; i <= k; i++)
        a *= -x * x / ((2 * i) * (2 * i + 1));

    return a;
}


// cos(x) = 1 - x^2/2! + x^4/4! - ...
double cos_term(int k, double x)
{
    double a = 1.0;

    for (int i = 1; i <= k; i++)
        a *= -x * x / ((2 * i - 1) * (2 * i));

    return a;
}


// exp(x) = 1 + x + x^2/2! + ...
double exp_term(int k, double x)
{
    double a = 1.0;

    for (int i = 1; i <= k; i++)
        a *= x / i;

    return a;
}

double power_factorial(double x, int m)
{
    double a = 1.0;
    x = fabs(x);

    for (int i = 1; i <= m; i++)
        a *= x / i;

    return a;
}

double sin_error(int n, double x)
{
    return power_factorial(x, 2 * n);
}

double cos_error(int n, double x)
{
    return power_factorial(x, 2 * n - 1);
}

double exp_error(int n, double x)
{
    return exp(fabs(x)) * power_factorial(x, n);
}

double taylor_sum(
    term_func term,
    error_func error,
    double x,
    int nmax,
    double eps,
    int check_eps,
    int *used,
    double *err
)
{
    double sum = 0.0;

    *used = 0;
    *err = 0.0;

    for (int k = 0; k < nmax; k++)
    {
        sum += term(k, x);
        (*used)++;

        *err = error(*used, x);

        if (check_eps && *err <= eps)
            break;

        if (!isfinite(sum) || !isfinite(*err))
            break;
    }

    return sum;
}

struct Function
{
    const char *name;
    ref_func reference;
    term_func term;
    error_func error;
};

struct Function functions[3] =
{
    {"sin(x)", sin, sin_term, sin_error},
    {"cos(x)", cos, cos_term, cos_error},
    {"exp(x)", exp, exp_term, exp_error}
};

int read_line(char *line, int size)
{
    if (fgets(line, size, stdin) == NULL)
    {
        printf("\nВвод завершен.\n");
        exit(0);
    }

    if (strchr(line, '\n') == NULL && !feof(stdin))
    {
        int c;

        while ((c = getchar()) != '\n' && c != EOF);

        printf("Слишком длинный ввод. Попробуйте еще раз.\n");
        return 0;
    }

    return 1;
}

int read_int(const char *message, int min, int max)
{
    char line[128];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (!read_line(line, sizeof(line)))
            continue;

        value = strtol(line, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (end == line || *end != '\0')
        {
            printf("Ошибка! Нужно ввести целое число.\n");
            continue;
        }

        if (value >= min && value <= max)
            return (int)value;

        printf("Введите число от %d до %d.\n", min, max);
    }
}

double read_double(const char *message)
{
    char line[128];
    char *end;
    double value;

    while (1)
    {
        printf("%s", message);

        if (!read_line(line, sizeof(line)))
            continue;

        value = strtod(line, &end);

        while (isspace((unsigned char)*end))
            end++;

        if (end == line || *end != '\0')
        {
            printf("Ошибка! Нужно ввести число.\n");
            continue;
        }

        if (isfinite(value))
            return value;

        printf("Число должно быть конечным.\n");
    }
}

int choose_function()
{
    printf("\nВыберите функцию:\n");
    printf("1. sin(x)\n");
    printf("2. cos(x)\n");
    printf("3. exp(x)\n");

    return read_int("Ваш выбор: ", 1, 3) - 1;
}

void first_mode()
{
    int choice = choose_function();

    double x = read_double("Введите точку x: ");

    double eps;

    while (1)
    {
        eps = read_double("Введите точность (не меньше 0.000001): ");

        if (eps >= MIN_EPS)
            break;

        printf("Ошибка! Точность не может быть меньше 0.000001.\n");
    }

    int nmax = read_int(
        "Введите количество слагаемых N (1-1000): ",
        1,
        MAX_N
    );

    double reference = functions[choice].reference(x);

    if (!isfinite(reference))
    {
        printf("Невозможно вычислить эталонное значение для этой точки.\n");
        return;
    }

    int used;
    double err = 0.0;

    double result = taylor_sum(
        functions[choice].term,
        functions[choice].error,
        x,
        nmax,
        eps,
        1,
        &used,
        &err
    );

    if (!isfinite(result))
    {
        printf("Произошло переполнение при вычислении ряда.\n");
        return;
    }

    double difference = fabs(reference - result);

    printf("\n РЕЗУЛЬТАТ \n");
    printf("Функция: %s\n", functions[choice].name);
    printf("Эталонное значение: %.12lf\n", reference);
    printf("Вычисленное значение: %.12lf\n", result);
    printf("Разница: %.12lf\n", difference);
    printf("Количество слагаемых: %d\n", used);
    printf("Оценка остатка ряда: %.12lf\n", err);

    if (err <= eps)
        printf("Требуемая точность достигнута.\n");
    else
        printf("Достигнуто максимальное количество слагаемых.\n");
}

void second_mode()
{
    int choice = choose_function();

    double x = read_double("Введите точку x: ");

    int nmax = read_int(
        "Введите количество экспериментов NMax (1-25): ",
        1,
        25
    );

    double reference = functions[choice].reference(x);

    if (!isfinite(reference))
    {
        printf("Невозможно вычислить эталонное значение для этой точки.\n");
        return;
    }

    printf("\n СЕРИЙНЫЙ ЭКСПЕРИМЕНТ \n");
    printf("Функция: %s\n", functions[choice].name);
    printf("Точка x: %.6lf\n", x);
    printf("Эталонное значение: %.12lf\n\n", reference);

    printf("%-15s %-25s %-25s\n",
           "Слагаемых",
           "Значение ряда",
           "Разница");

    for (int n = 1; n <= nmax; n++)
    {
        int used;
        double err = 0.0;
        double result = taylor_sum(
            functions[choice].term,
            functions[choice].error,
            x,
            n,
            0.0,
            0,
            &used,
            &err
        );

        if (!isfinite(result))
        {
            printf("Ошибка вычисления при N = %d\n", n);
            break;
        }

        double difference = fabs(reference - result);

        printf("%-15d %-25.12lf %-25.12lf\n",
               n, result, difference);
    }
}

int main()
{
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");

    int mode;
    while (1)
    {
        printf("\n \n");
        printf("       РЯДЫ ТЕЙЛОРА\n");
        printf("\n");

        printf("1. Однократный расчет\n");
        printf("2. Серийный эксперимент\n");
        printf("0. Выход из программы\n");

        mode = read_int("Выберите режим: ", 0, 2);

        if (mode == 0)
        {
            printf("Программа завершена.\n");
            break;
        }

        if (mode == 1)
            first_mode();
        else
            second_mode();

        printf("\nРасчет завершен. Возвращаемся в меню.\n");
    }

    return 0;
}