#include "series.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double wrap_angle(double x) {
    double two_pi = 2.0 * M_PI;
    double r = fmod(x, two_pi);
    if (r > M_PI) r -= two_pi;
    if (r < -M_PI) r += two_pi;
    return r;
}

double series_sin(double x, int max_terms, int *used_terms, double eps, int use_eps) {
    double xr = wrap_angle(x);
    double term = xr;
    double sum = term;
    int k = 1;
    *used_terms = 1;

    while (k < max_terms) {
        if (use_eps && fabs(term) < eps) {
            break;
        }
        term = -term * xr * xr / ((2.0 * k) * (2.0 * k + 1.0));
        sum += term;
        (*used_terms)++;
        k++;
    }
    return sum;
}

double series_cos(double x, int max_terms, int *used_terms, double eps, int use_eps) {
    double xr = wrap_angle(x);
    double term = 1.0;
    double sum = term;
    int k = 1;
    *used_terms = 1;

    while (k < max_terms) {
        if (use_eps && fabs(term) < eps) {
            break;
        }
        term = -term * xr * xr / ((2.0 * k - 1.0) * (2.0 * k));
        sum += term;
        (*used_terms)++;
        k++;
    }
    return sum;
}

double series_exp(double x, int max_terms, int *used_terms, double eps, int use_eps) {
    double term = 1.0;
    double sum = term;
    int k = 1;
    *used_terms = 1;

    while (k < max_terms) {
        if (use_eps && fabs(term) < eps) {
            break;
        }
        term = term * x / k;
        sum += term;
        (*used_terms)++;
        k++;
    }
    return sum;
}

double series_sinh(double x, int max_terms, int *used_terms, double eps, int use_eps) {
    double term = x;
    double sum = term;
    int k = 1;
    *used_terms = 1;

    while (k < max_terms) {
        if (use_eps && fabs(term) < eps) {
            break;
        }
        term = term * x * x / ((2.0 * k) * (2.0 * k + 1.0));
        sum += term;
        (*used_terms)++;
        k++;
    }
    return sum;
}
