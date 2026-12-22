#include "taylor.h"
#include <math.h>

double sin_coef(int k)
{
    if (k % 2 == 0)
        return 0;
    
    int n = k / 2;
    return n % 2 == 0 ? 1 : -1;
}

double cos_coef(int k)
{
    if (k % 2 == 1)
        return 0;
    
    int n = k / 2;
    return n % 2 == 0 ? 1 : -1;
}

double exp_coef(int k)
{
    return 1;
}

double ch_coef(int k)
{
    if (k % 2 == 1)
        return 0;

    return 1;
}

double pow_factorial(double x, int N)
{
    double previous_num = 1.0;
    for (int i = 1; i <= N; ++i)
        previous_num = previous_num * fabs(x) / i;

    return previous_num;
}

double sin_precision_lagrange(double x, int N)
{
    return pow_factorial(x, N);
}

double cos_precision_lagrange(double x, int N)
{
    return pow_factorial(x, N);
}

double exp_precision_lagrange(double x, int N)
{
    if (x >= 0)
        return exp(x) * pow_factorial(x, N);
    else
        return pow_factorial(x, N);
}

double ch_precision_lagrange(double x, int N)
{
    if (N % 2 == 0)
        return cosh(fabs(x)) * pow_factorial(x, N);
    else
        return sinh(fabs(x)) * pow_factorial(x, N);
}

double taylor(double (*coef)(int), double(*precision)(double, int), double x, int Nmax, double user_precision, int* terms_used, int stop_on_percision)
{
    double sum = 0;
    double previous_term = 1.0;

    for(int k = 0; k < Nmax; k++)
    {
        if (k > 0)
            previous_term = previous_term * x / k;

        sum += coef(k) * previous_term;

        ++(*terms_used);

        if (stop_on_percision && precision(x, k + 1) <= user_precision)
            break;
    }

    return sum;
}