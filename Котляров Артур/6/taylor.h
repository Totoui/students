#ifndef TAYLOR_H
#define TAYLOR_H

double taylor_sqrt(double x, double esp, int n_max, int* used_n);
double taylor_sin(double x, double esp, int n_max, int* used_n );
double taylor_cos(double x, double esp, int n_max, int* used_n );
double taylor_exp(double x, double esp, int n_max, int* used_n );
double rit_sqrt(double x);

#endif