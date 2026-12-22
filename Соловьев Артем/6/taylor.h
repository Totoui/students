#ifndef TAYLOR_H
#define TAYLOR_H

#define TAYLOR_VARIANTS 4
#define TAYLOR_N_MAX 1000
#define TAYLOR_NMAX_LIMIT 25
#define TAYLOR_EPS_MIN 0.000001

enum {
    TAYLOR_OK = 0,
    TAYLOR_DOMAIN = 1,
    TAYLOR_OVERFLOW = 2
};

typedef double (*TaylorTermFn)(int k, double argument, double prev);
typedef double (*TaylorErrorFn)(int terms_done, double argument, double next_term);

typedef struct TaylorSeries {
    double argument;
    double scale;
    double offset;
    TaylorTermFn next;
    TaylorErrorFn bound;
} TaylorSeries;

typedef int (*TaylorPrepareFn)(double input, TaylorSeries *series);

typedef struct TaylorVariant {
    const char *name;
    double (*reference)(double);
    TaylorPrepareFn prepare;
} TaylorVariant;

extern const TaylorVariant taylor_variants[TAYLOR_VARIANTS];

int taylor_prepare_sin(double input, TaylorSeries *series);
int taylor_prepare_cos(double input, TaylorSeries *series);
int taylor_prepare_exp(double input, TaylorSeries *series);
int taylor_prepare_arcsin(double input, TaylorSeries *series);

double taylor_sin_term(int k, double argument, double prev);
double taylor_cos_term(int k, double argument, double prev);
double taylor_alternating_bound(int terms_done, double argument, double next_term);
double taylor_pi(void);

int taylor_once(int variant_id, double argument, double eps, int nmax,
                double *reference, double *estimate, int *terms_done);

int taylor_table(int variant_id, double argument, int nmax,
                 double *reference, double *estimates, int *rows_filled);

#endif
