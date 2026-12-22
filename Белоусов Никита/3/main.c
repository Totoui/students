#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void get_random_number(int length, int* arr)
{
    arr[0] = (rand() % 9) + 1;

    for (int i = 1; i < length; ++i)
    {
        int random_digit = rand() % 10;

        for (int j = 0; j < i; ++j)
        {
            while (random_digit == arr[j])
            {
                random_digit = rand() % 10;
                j = -1;
            }
        }

        arr[i] = random_digit;
    }
}

int main()
{
    srand(time(NULL));

    int num_length = 0;
    while (num_length < 2 || num_length > 5)
    {
        printf("Enter guess number length (from 2 to 5): ");
        scanf("%d", &num_length);
    }

    int number[num_length];
    get_random_number(num_length, number);

    int ch;
    while ((ch = getchar()) != '\n');

    while (1)
    {
        printf("Enter your guess: ");

        int user_number[num_length];
        int index = 0;
        while ((ch = getchar()) != '\n')
        {
            user_number[index] = ch - '0';
            ++index;
        }

        int win = 1;
        for (int i = 0; i < num_length; ++i)
        {
            if (number[i] != user_number[i])
                win = 0;
        }

        if (win)
        {
            printf("You win!");
            break;
        }

        int bulls = 0;
        int cows = 0;

        for (int i = 0; i < num_length; ++i)
        {
            for (int j = 0; j < num_length; ++j)
            {
                if (user_number[i] == number[j])
                {
                    if (i == j)
                        ++bulls;
                    else
                        ++cows;
                }
            }
        }

        printf("Bulls: %d, Cows: %d\n", bulls, cows);
    }
    
    return 0;
}