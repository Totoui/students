#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main()
{
    int n;
    printf("Введите длину числа (от 2 до 5): ");
    scanf("%d", &n);

    while (n < 2 || n > 5)
    {
        printf("Введите число от 2 до 5: ");
        scanf("%d", &n);
    }

    srand(time(0));
    char secret[6] = "";
    
    while (strlen(secret) < n)
    {
        int digit = rand() % 10;
        char c = '0' + digit;

        if (strchr(secret, c) == NULL)
        {
            int len = strlen(secret);
            secret[len] = c;
            secret[len + 1] = '\0';
        }
    }
    char guess[100];
    int attempts = 0;
    int win = 0;

    printf("\nИгра 'Быки и коровы' началась!\n");

    while (!win)
    {
        printf("\nВведите число из %d неповторяющихся цифр: ", n);

        scanf("%99s", guess);
        int correct = 1;

        if (strlen(guess) != n)
        {
            correct = 0;
        }
        else
        {
            for (int i = 0; i < n; i++)
            {
                for (int j = i + 1; j < n; j++)
                {
                    if (guess[i] == guess[j])
                    {
                        correct = 0;
                    }
                }
            }
        }

        if (!correct)
        {
            printf("Ошибка! Введите %d неповторяющихся цифр.\n", n);
            continue;
        }

        attempts++;

        int bulls = 0;
        int cows = 0;

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (guess[i] == secret[j])
                {
                    if (i == j)
                    {
                        bulls++;
                    }
                    else
                    {
                        cows++;
                    }
                }
            }
        }

        printf("Быки: %d\n", bulls);
        printf("Коровы: %d\n", cows);

        if (bulls == n)
        {
            win = 1;
        }
    }

    printf("\nПоздравляем! Вы угадали число: %s\n", secret);

    printf("Количество попыток: %d\n", attempts);

    return 0;
}