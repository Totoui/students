#include "taylor.h"

#include <math.h>

static double ArcsinTerm(int TermNo, double Point, double Previous)
{
    if (TermNo == 0)
    {
        return Point;
    }
    double Odd = 2.0 * TermNo - 1.0;
    return Previous * Point * Point * Odd * Odd /
           ((2.0 * TermNo) * (2.0 * TermNo + 1.0));
}

static double ArcsinErrorLimit(int UsedTerms, double Point, double NextTerm)
{
    double Square = Point * Point;

    (void)UsedTerms;
    if (!isfinite(NextTerm) || Square >= 1.0)
    {
        return INFINITY;
    }
    if (Square == 0.0)
    {
        return 0.0;
    }
    return fabs(NextTerm) / (1.0 - Square);
}

int taylor_prepare_arcsin(double Point, TaylorSeries *Series)
{
    double Magnitude = fabs(Point);

    if (Magnitude > 1.0)
    {
        return TAYLOR_DOMAIN;
    }
    if (Point < 0.0)
    {
        (*Series).scale = -1.0;
    }
    if (Magnitude > 0.7071067811865476)
    {
        (*Series).offset = (*Series).scale * (taylor_pi() / 2.0);
        (*Series).scale = -(*Series).scale;
        Magnitude = sqrt(1.0 - Magnitude * Magnitude);
    }

    (*Series).argument = Magnitude;
    (*Series).next = ArcsinTerm;
    (*Series).bound = ArcsinErrorLimit;
    return TAYLOR_OK;
}
