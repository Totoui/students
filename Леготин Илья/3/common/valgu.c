#include <hidden_file/valgu.h>
#include <string.h>
int valid_guess(char *guess, int n)
{
    if (strlen(guess) != (size_t)n)
        return 0;

    for (int i = 0; i < n; i++)
    {
        if (guess[i] < '0' || guess[i] > '9')
            return 0;

        for (int j = 0; j < i; j++)
        {
            if (guess[i] == guess[j])
                return 0;
        }
    }

    return 1;
}