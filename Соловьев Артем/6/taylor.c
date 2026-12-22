#include "taylor.h"

#include <math.h>
#include <stddef.h>

double taylor_pi(void)
{
    return acos(-1.0);
}

double taylor_alternating_bound(int UsedTerms, double Point, double NextTerm)
{
    (void)UsedTerms;
    (void)Point;
    return fabs(NextTerm);
}

const TaylorVariant taylor_variants[TAYLOR_VARIANTS] = {
    {"sin(x)", sin, taylor_prepare_sin},
    {"cos(x)", cos, taylor_prepare_cos},
    {"exp(x)", exp, taylor_prepare_exp},
    {"arcsin(x)", asin, taylor_prepare_arcsin}
};

typedef struct SeriesRun {
    double Sum;
    int UsedTerms;
    int Overflow;
} SeriesRun;

static double RestoreValue(const TaylorSeries *Series, double Sum)
{
    return (*Series).offset + (*Series).scale * Sum;
}

static int PrepareSeries(int FunctionDes, double Point, TaylorSeries *Series)
{
    if (!isfinite(Point))
    {
        return TAYLOR_DOMAIN;
    }

    (*Series).scale = 1.0;
    (*Series).offset = 0.0;
    return taylor_variants[FunctionDes].prepare(Point, Series);
}

static SeriesRun CalculateSeries(const TaylorSeries *Series, double Accuracy, int TermLimit,
                                 int CheckAccuracy, double *Estimates)
{
    SeriesRun Result = {0.0, 0, 0};
    double Term = 0.0;

    for (int TermNo = 0; TermNo < TermLimit; TermNo++)
    {
        Term = (*Series).next(TermNo, (*Series).argument, Term);
        double NewSum = Result.Sum + Term;
        if (!isfinite(Term) || !isfinite(NewSum))
        {
            Result.Overflow = 1;
            return Result;
        }
        Result.Sum = NewSum;
        Result.UsedTerms = TermNo + 1;
        if (Estimates != NULL)
        {
            Estimates[TermNo] = RestoreValue(Series, Result.Sum);
        }
        if (CheckAccuracy)
        {
            double NextTerm = (*Series).next(TermNo + 1, (*Series).argument, Term);
            double ErrorLimit = (*Series).bound(TermNo + 1, (*Series).argument, NextTerm);
            if (isfinite(ErrorLimit) && ErrorLimit <= Accuracy)
            {
                return Result;
            }
        }
    }
    return Result;
}

int taylor_once(int FunctionDes, double Point, double Accuracy, int TermLimit,
                double *Reference, double *Estimate, int *UsedTerms)
{
    TaylorSeries Series;
    int Status = PrepareSeries(FunctionDes, Point, &Series);

    if (Status != TAYLOR_OK)
    {
        return Status;
    }
    *Reference = taylor_variants[FunctionDes].reference(Point);
    SeriesRun Result = CalculateSeries(&Series, Accuracy, TermLimit, 1, NULL);
    *UsedTerms = Result.UsedTerms;
    if (Result.Overflow && Result.UsedTerms == 0)
    {
        return TAYLOR_OVERFLOW;
    }
    *Estimate = RestoreValue(&Series, Result.Sum);
    return Result.Overflow ? TAYLOR_OVERFLOW : TAYLOR_OK;
}

int taylor_table(int FunctionDes, double Point, int NumberOfExperiments,
                 double *Reference, double *Estimates, int *NumberOfRows)
{
    if (NumberOfExperiments < 1 || NumberOfExperiments > TAYLOR_NMAX_LIMIT)
    {
        return TAYLOR_DOMAIN;
    }
    TaylorSeries Series;
    int Status = PrepareSeries(FunctionDes, Point, &Series);
    if (Status != TAYLOR_OK)
    {
        return Status;
    }
    *Reference = taylor_variants[FunctionDes].reference(Point);
    SeriesRun Result = CalculateSeries(&Series, 0.0, NumberOfExperiments, 0, Estimates);
    *NumberOfRows = Result.UsedTerms;
    return Result.Overflow ? TAYLOR_OVERFLOW : TAYLOR_OK;
}
