#include "taylor.h"

#include <math.h>
#include <stdio.h>

static int SelectFunction(int *FunctionDes);
static int ReadInteger(const char *Prompt, int Min, int Max, int *Answer);
static int ReadNumber(const char *Prompt, double *Answer);
static void SingleCalculation(int FunctionDes, double Point);
static void SerialExperiment(int FunctionDes, double Point);

int main(void){
    int ModeDes;
    int FunctionDes;
    double Point;

    printf ("Taylor series: sin, cos, exp, arcsin.\n");
    if (!ReadInteger("Mode (1 = single calculation, 2 = series of experiments):",
                     1, 2, &ModeDes) ||
        !SelectFunction(&FunctionDes) ||
        !ReadNumber("Enter x:", &Point))
    {
        return 0;
    }
    if (ModeDes == 1)
    {
        SingleCalculation(FunctionDes, Point);
    } else {
        SerialExperiment(FunctionDes, Point);
    }
    return 0;
}

static void ClearLine(void)
{
    int Symbol;

    while ((Symbol = getchar()) != '\n' && Symbol != EOF)
    {
    }
}

static int ReadInteger(const char *Prompt, int Min, int Max, int *Answer)
{
    for (;;)
    {
        int Value;
        printf ("%s\n", Prompt);
        fflush(stdout);
        int ReadCount = scanf("%d", &Value);
        if (ReadCount == EOF)
        {
            return 0;
        }
        ClearLine();
        if (ReadCount != 1)
        {
            printf ("Enter an integer.\n");
            continue;
        }
        if (Value < Min || Value > Max)
        {
            printf ("Enter a value from %d to %d.\n", Min, Max);
            continue;
        }
        *Answer = Value;
        return 1;
    }
}

static int ReadNumber(const char *Prompt, double *Answer)
{
    for (;;)
    {
        double Value;
        printf ("%s\n", Prompt);
        fflush(stdout);
        int ReadCount = scanf("%lf", &Value);
        if (ReadCount == EOF)
        {
            return 0;
        }
        ClearLine();
        if (ReadCount != 1 || !isfinite(Value))
        {
            printf ("Enter a finite number. Use a period as the decimal separator.\n");
            continue;
        }
        *Answer = Value;
        return 1;
    }
}

static int ReadAccuracy(double *Accuracy)
{
    for (;;)
    {
        if (!ReadNumber("Requested accuracy (at least 0.000001):", Accuracy))
        {
            return 0;
        }
        if (*Accuracy + 1e-12 < TAYLOR_EPS_MIN)
        {
            printf ("Requested accuracy must be at least 0.000001.\n");
            continue;
        }
        return 1;
    }
}

static void PrintError(int Status)
{
    if (Status == TAYLOR_DOMAIN)
    {
        printf ("Arcsine is defined only for x in [-1, 1].\n");
    } else if (Status == TAYLOR_OVERFLOW)
    {
        printf ("A series term or partial sum exceeded the range of double. Try an x closer to zero.\n");
    }
}

static void SingleCalculation(int FunctionDes, double Point)
{
    double Accuracy;
    int TermLimit;

    if (!ReadAccuracy(&Accuracy) ||
        !ReadInteger("Number of terms N (1 to 1000):", 1, TAYLOR_N_MAX, &TermLimit))
    {
        return;
    }
    double Reference;
    double Result;
    int UsedTerms;
    int Status = taylor_once(FunctionDes, Point, Accuracy, TermLimit, &Reference,
                             &Result, &UsedTerms);
    if (Status == TAYLOR_DOMAIN)
    {
        PrintError(Status);
        return;
    }
    printf ("\nFunction:   %s\n", taylor_variants[FunctionDes].name);
    printf ("Reference:  %.12g\n", Reference);
    if (UsedTerms > 0)
    {
        printf ("Estimate:   %.12g\n", Result);
        printf ("Difference: %.12g\n", Result - Reference);
        printf ("Terms used: %d\n", UsedTerms);
    }
    if (Status == TAYLOR_OVERFLOW)
    {
        PrintError(Status);
    }
}

static void SerialExperiment(int FunctionDes, double Point)
{
    int NumberOfExperiments;

    if (!ReadInteger("Number of experiments NMax (1 to 25):",
                     1, TAYLOR_NMAX_LIMIT, &NumberOfExperiments))
    {
        return;
    }
    double Reference;
    double Results[TAYLOR_NMAX_LIMIT];
    int NumberOfRows = 0;
    int Status = taylor_table(FunctionDes, Point, NumberOfExperiments, &Reference,
                              Results, &NumberOfRows);
    if (Status == TAYLOR_DOMAIN)
    {
        PrintError(Status);
        return;
    }
    printf ("\nFunction: %s\n", taylor_variants[FunctionDes].name);
    printf ("Reference: %.12g\n", Reference);
    printf ("%14s    %-18s  %s\n", "Terms (n)", "Estimate", "Difference (estimate - reference)");
    for (int Row = 0; Row < NumberOfRows; Row++)
    {
        printf ("%14d    %-18.12g  %.12g\n", Row + 1, Results[Row], Results[Row] - Reference);
    }
    if (Status == TAYLOR_OVERFLOW)
    {
        PrintError(Status);
    }
}

static int SelectFunction(int *FunctionDes)
{
    printf ("Select a function:\n");
    for (int Entry = 0; Entry < TAYLOR_VARIANTS; Entry++)
    {
        printf ("  %d - %s\n", Entry + 1, taylor_variants[Entry].name);
    }
    int Selection;
    if (!ReadInteger("Enter the function number:", 1, TAYLOR_VARIANTS, &Selection))
    {
        return 0;
    }
    *FunctionDes = Selection - 1;
    return 1;
}
