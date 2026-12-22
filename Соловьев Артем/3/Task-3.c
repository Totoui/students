#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_DIGITS 2
#define MAX_DIGITS 5

static int ReadLine(char Digits[], int Limit)
{
    int Length = 0;
    int Symbol;

    while ((Symbol = getchar()) != '\n' && Symbol != EOF)
    {
        if (Length < Limit)
        {
            Digits[Length++] = (char)Symbol;
        } else {
            Length = Limit + 1;
        }
    }
    if (Length == 0 && Symbol == EOF)
    {
        return -1;
    }
    return Length;
}

static void MakeSecret(char Secret[], int Length)
{
    int Used[10] = {0};
    for (int Position = 0; Position < Length; Position++)
    {
        int Digit;
        do {
            Digit = rand() % 10;
        } while (Used[Digit] || (Position == 0 && Digit == 0));
        Secret[Position] = (char)('0' + Digit);
        Used[Digit] = 1;
    }
}

static int ValidGuess(const char Guess[], int Length)
{
    int Used[10] = {0};
    if (Guess[0] == '0')
    {
        return 0;
    }
    for (int Position = 0; Position < Length; Position++)
    {
        int Digit = Guess[Position] - '0';
        if (Digit < 0 || Digit > 9 || Used[Digit])
        {
            return 0;
        }
        Used[Digit] = 1;
    }
    return 1;
}

static void ScoreGuess(const char Secret[], const char Guess[], int Length,
                       int *Bulls, int *Cows)
{
    *Bulls = 0;
    *Cows = 0;
    for (int Position = 0; Position < Length; Position++)
    {
        if (Secret[Position] == Guess[Position])
        {
            ++*Bulls;
        } else {
            for (int Other = 0; Other < Length; Other++)
            {
                if (Guess[Position] == Secret[Other])
                {
                    ++*Cows;
                    break;
                }
            }
        }
    }
}

int main(void)
{
    char Secret[MAX_DIGITS];
    char Guess[MAX_DIGITS];
    int Length;

    printf ("Bulls and Cows\n");
    for (;;)
    {
        printf ("Enter the number of digits (2-5): ");
        fflush(stdout);
        int ReadCount = ReadLine(Guess, MAX_DIGITS);
        if (ReadCount < 0)
        {
            return 0;
        }
        if (ReadCount == 1 && Guess[0] >= '0' + MIN_DIGITS &&
            Guess[0] <= '0' + MAX_DIGITS)
        {
            Length = Guess[0] - '0';
            break;
        }
        printf ("Choose a number from 2 to 5.\n");
    }

    srand((unsigned int)time(NULL));
    MakeSecret(Secret, Length);
    for (;;)
    {
        printf ("Enter your guess: ");
        fflush(stdout);
        int ReadCount = ReadLine(Guess, MAX_DIGITS);
        if (ReadCount < 0)
        {
            return 0;
        }
        if (ReadCount != Length || !ValidGuess(Guess, Length))
        {
            printf ("Enter a %d-digit number with no repeated digits or leading zero.\n",
                    Length);
            continue;
        }
        int Bulls, Cows;
        ScoreGuess(Secret, Guess, Length, &Bulls, &Cows);
        printf ("Bulls: %d, Cows: %d\n", Bulls, Cows);
        if (Bulls == Length)
        {
            printf ("You win!\n");
            return 0;
        }
    }
}
