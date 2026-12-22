#include "taylor.h"

#include <math.h>

double taylor_sin_term(int TermNo, double Angle, double Previous)
{
    if (TermNo == 0)
    {
        return Angle;
    }
    return -Previous * Angle * Angle / ((2.0 * TermNo) * (2.0 * TermNo + 1.0));
}

int taylor_prepare_sin(double Point, TaylorSeries *Series)
{
    double Pi = taylor_pi();
    double Period = 2.0 * Pi;
    double Angle = fmod(Point, Period);

    if (Angle > Pi)
    {
        Angle -= Period;
    } else if (Angle < -Pi)
    {
        Angle += Period;
    }
    if (Angle < 0.0)
    {
        (*Series).scale = -1.0;
        Angle = -Angle;
    }
    if (Angle > Pi / 2.0)
    {
        Angle = Pi - Angle;
    }

    (*Series).next = taylor_sin_term;
    if (Angle > Pi / 4.0)
    {
        (*Series).next = taylor_cos_term;
        Angle = Pi / 2.0 - Angle;
    }
    (*Series).argument = Angle;
    (*Series).bound = taylor_alternating_bound;
    return TAYLOR_OK;
}
