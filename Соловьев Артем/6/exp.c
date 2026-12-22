#include "taylor.h"

#include <math.h>

static double ExpTerm(int TermNo, double Point, double Previous)
{
    if (TermNo == 0)
    {
        return 1.0;
    }
    return Previous * Point / (double)TermNo;
}

static double ExpErrorLimit(int UsedTerms, double Point, double NextTerm)
{
    double Divisor = (double)UsedTerms + 1.0;

    if (!isfinite(NextTerm))
    {
        return INFINITY;
    }
    if (Point < 0.0)
    {
        if (Divisor >= -Point)
        {
            return fabs(NextTerm);
        }
        return INFINITY;
    }
    if (Divisor <= Point)
    {
        return INFINITY;
    }
    return fabs(NextTerm) * Divisor / (Divisor - Point);
}

int taylor_prepare_exp(double Point, TaylorSeries *Series)
{
    (*Series).argument = Point;
    (*Series).next = ExpTerm;
    (*Series).bound = ExpErrorLimit;
    return TAYLOR_OK;
}
