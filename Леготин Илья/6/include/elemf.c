#include "../hidden_file/common.h"
#include "../hidden_file/elemf.h"
#include "../hidden_file/fctr.h"

#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

double sin_tl(double *x, short *n, double *acc)
{
    // повысим точность вычисления
    if (*x > 2*PI || *x < -2*PI)
    {
        *x = *x - floor((*x/(2*PI)))*2*PI;
    }

    // определяем точность для пользователя

    short *i = malloc(sizeof(short));

    *i = 0;

    while (fctr((double)(*i + 1)) < 1.0 / *acc && *i < MAX_I)
    {
        (*i)++;
    }

    *n = *n > *i ? *i : *n;
    *n = *n > MAX_N ? MAX_N : *n;


    // // функция тейлора для синуса
    double sin_tl = 0.0;

    for (double k=0; k<*n; k++)
    {
        // ряд тейлора для синуса
        sin_tl += pow(-1, k) * pow(*x, 2*k+1) / fctr(2*k+1);
    }

    free(i);

    return sin_tl;

}

double cos_tl(double *x, short *n, double *acc)
{
    // повысим точность вычислений
    if (*x > 2*PI || *x < -2*PI)
    {
        *x = *x - floor((*x/(2*PI)))*2*PI;
    }
    

// определяем точность для пользователя

    short *i = malloc(sizeof(short));

    *i = 0;
    while (fctr((double)(*i + 1)) < 1.0 / *acc && *i < MAX_I)
    {
        (*i)++;
    }

    *n = *n > *i ? *i : *n;
    *n = *n > MAX_N ? MAX_N : *n;


     // функция тейлора для косинуса

    double cos_tl = 1;
    for (short k=1; k<*n; k++)
    {
        // ряд тейлора для косинуса
        cos_tl += pow(-1, k) * pow(*x, 2*k) / fctr(2*k);
    }

    free(i);
    return cos_tl;

}

double exp_tl(double *x, short *n, double *acc)
{
    *n = *n > MAX_N ? MAX_N : *n;
    
    // функция тейлора для экспоненты

    double exp_tl = 1.0;
    *acc = *acc > 1 ? *acc : 1 / *acc;

    for (short k=1; k<*n; k++)
    {
        if (exp_tl > *acc)
        {
            *n = k;
            break;
        }
        else
        {
            exp_tl += pow(*x, k) / fctr(k);
        }
        
        
    }
    
    return exp_tl;
}

double sinh_tl (double *x, short *n, double *acc)
{
    *n = *n > MAX_N ? MAX_N : *n;

    short *i = malloc(sizesh);

    *i = 0;
    double x0 = 0.0;
    while (x0 < *acc)
    {
        if (*i % 2 == 0)
        {
            x0 = fabs((pow(3, (*x/2) - pow(3, (-*x/2)))) / fctr(2*(*i)) * pow(*x, 2*(*i)));
        }
        else
        {
            x0 = fabs((pow(3, (*x/2) + pow(3, (-*x/2)))) / fctr(2*(*i)+1) * pow(*x, (2*(*i)+1)));
        }
        (*i)++;
    }

    *n = *n > 2*(*i) ? (((*i) % 2)==0 ? 2*(*i) : 2*(*i)+1): *n;
    
    // функция тейлора для экспоненты

    double sinh_tl = 0.0;


    for (short k=0; k<*n; k++)
    {
        sinh_tl += (pow(*x, (2*k+1)) / fctr(2*k+1));    
    }
    free(i);
    return sinh_tl;
}
