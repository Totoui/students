#include "../include/fctr.h"

double fctr(double n)
{
    double prsv = 1;

    for(double k=1; k<n+1.0; k++)
    {
        prsv *= k;
    }
    
    return prsv;
}