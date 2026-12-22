#include "taylor.h"

#include <math.h>

double taylor_cos_term(int TermNo, double Angle, double Previous)
{
    if (TermNo == 0)
    {
        return 1.0;
    }
    return -Previous * Angle * Angle / ((2.0 * TermNo - 1.0) * (2.0 * TermNo));
}

int taylor_prepare_cos(double Point, TaylorSeries *Series)
{
    double Pi = taylor_pi();
    double Period = 2.0 * Pi;
    double Angle = fabs(fmod(Point, Period));

    if (Angle > Pi)
    {
        Angle = Period - Angle;
    }
    if (Angle > Pi / 2.0)
    {
        (*Series).scale = -1.0;
        Angle = Pi - Angle;
    }

    (*Series).next = taylor_cos_term;
    if (Angle > Pi / 4.0)
    {
        (*Series).next = taylor_sin_term;
        Angle = Pi / 2.0 - Angle;
    }
    (*Series).argument = Angle;
    (*Series).bound = taylor_alternating_bound;
    return TAYLOR_OK;
}
