#include <stdio.h>
#include <math.h>
#include "taylor.h"

int main()
{
    double (*reference_funcs[4])(double) = {sin, cos, exp, cosh};
    double (*coef_funcs[4])(int) = {sin_coef, cos_coef, exp_coef, ch_coef};
    double (*precision_funcs[4])(double, int) = {sin_precision_lagrange, cos_precision_lagrange, exp_precision_lagrange, ch_precision_lagrange};

    int mode = 0;
    printf("Choouse mode:\n0.Single calculation\n1.Series experiment\nYour choice: ");
    scanf("%d", &mode);

    if (mode != 0 && mode != 1)
    {
        printf("Invalid mode!");
        return 0;
    }

    int index = 0;
    printf("Choose function:\n0.sin\n1.cos\n2.exp\n3.ch\nYour choice: ");
    scanf("%d", &index);

    if (index > 3 || index < 0)
    {
        printf("Invalid function!");
        return 0;
    }

    double x = 0;
    printf("Enter x: ");
    scanf("%lf", &x);

    double reference = reference_funcs[index](x);

    if (index == 0 || index == 1)
        x = fmod(x, 2 * M_PI);

    if (mode == 0)
    {
        double precision = 0.000001;
        printf("Enter reqired precision (from 0.000001 and more): ");
        scanf("%lf", &precision);

        if (precision < 0.000001)
        {
            printf("Invalid precision!");
            return 0;
        }

        int N = 0;
        printf("Enter the maximum number of terms (from 1 to 1000): ");
        scanf("%d", &N);

        if (N > 1000 || N < 1)
        {
            printf("Invalid count!");
            return 0;
        }

        int terms_used = 0;

        double result = taylor(coef_funcs[index], precision_funcs[index], x, N, precision, &terms_used, 1);
        double diff = fabs(result - reference);

        printf("Reference value: %.10f\n", reference);
        printf("Taylor approximation: %.10f\n", result);
        printf("Diff: %.10f\n", diff);
        printf("Terms used: %d\n", terms_used);
    }
    else if (mode == 1)
    {
        int Nmax = 0;
        printf("Enter the maximum number of terms for last experiment (from 1 to 25): ");
        scanf("%d", &Nmax);

        if (Nmax > 25 || Nmax < 1)
        {
            printf("Invalid count!");
            return 0;
        }

        int foo = 0;

        printf("Reference value: %.10f\n", reference);
        printf("Terms\tAproximation\tDifference\n");
        for (int i = 0; i < Nmax; ++i)
        {
            double result = taylor(coef_funcs[index], precision_funcs[index], x, i + 1, 0, &foo, 0);
            double diff = fabs(result - reference);

            printf("%d\t%.10f\t%.10f\n", i + 1, result, diff);
        }
    }

    return 0;
}