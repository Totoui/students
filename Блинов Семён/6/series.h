#ifndef SERIES_H
#define SERIES_H

typedef double (*RefFunc)(double);
typedef double (*SeriesFunc)(double x, int max_terms, int *used_terms, double eps, int use_eps);

typedef struct {
    const char *name;
    RefFunc ref_fn;
    SeriesFunc series_fn;
} TaylorFunction;

double series_sin(double x, int max_terms, int *used_terms, double eps, int use_eps);
double series_cos(double x, int max_terms, int *used_terms, double eps, int use_eps);
double series_exp(double x, int max_terms, int *used_terms, double eps, int use_eps);
double series_sinh(double x, int max_terms, int *used_terms, double eps, int use_eps);

#endif
