#include <math.h>
#include "taylor.h"

double taylor_exp(double x, double esp, int n_max, int* used_n) {
    
    double sum = 0;
    double term = 1;
    int count = 0;

    while (count < n_max && fabs(term) > esp) {
        sum += term;
        count++;
        term = term * (x)/(count);
    }

    *used_n = count;
    return sum;
}

double taylor_sin(double x, double esp, int n_max, int* used_n ) {
    double sum = 0;
    double term = x;
    int count = 0;

    while ((count < n_max ) && (fabs(term) > esp)) {
        sum += term;
        count++;
        term *= -x*x/(2*count*(2*count + 1));
    }
    *used_n = count;
    return sum;
    
}

double taylor_cos(double x, double esp, int n_max, int* used_n ) {
    double sum = 0;
    double term = 1;
    int count = 0;

    while ((count < n_max ) && (fabs(term) > esp)) {
        sum += term;
        count++;
        term *= -x*x/((2*count)*(2*count - 1));
    }
    *used_n = count;
    return sum;
    
}

double taylor_sqrt(double x, double esp, int n_max, int* used_n ) {
    double sum = 0;
    double term = 1;
    int count = 0;

    while ((count < n_max ) && (fabs(term) > esp)) {
        sum += term;
        count++;
        term *= (3.0 - 2.0*count)/(2.0*count)*x;
    }
    *used_n = count;
    return sum;
    
}    

double rit_sqrt(double x) {
    return sqrt(1+x);
    }

