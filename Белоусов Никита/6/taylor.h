#ifndef  TAYLOR_H
#define TAYLOR_H

double sin_coef(int k);
double cos_coef(int k);
double exp_coef(int k);
double ch_coef(int k);

double sin_precision_lagrange(double x, int N);
double cos_precision_lagrange(double x, int N);
double exp_precision_lagrange(double x, int N);
double ch_precision_lagrange(double x, int N);

double taylor(double (*coef)(int), double(*precision)(double, int), double x, int Nmax, double user_precision, int* terms_used, int stop_on_percision);

#endif