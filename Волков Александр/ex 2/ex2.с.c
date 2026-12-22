#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int mode;
    int attempts = 0;

    puts("1 - You guess");
    puts("2 - The computer guesses");
    printf("Choose a mode: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        puts("Invalid mode.");
        return 1;
    }

    if (mode == 1) {
        srand((unsigned int)time(NULL));
        int secret = 1 + rand() % 1000;

        for (;;) {
            int guess;
            printf("Enter your guess (1 to 1000): ");

            if (scanf("%d", &guess) != 1) {
                puts("Expected an integer.");
                return 1;
            }

            if (guess < 1 || guess > 1000) {
                puts("Your guess must be between 1 and 1000.");
                continue;
            }

            attempts++;

            if (guess == secret) {
                puts("Correct!");
                break;
            }

            if (guess < secret) {
                puts("The secret number is higher.");
            } else {
                puts("The secret number is lower.");
            }
        }
    } else {
        int secret;
        int left = 1;
        int right = 1000;

        printf("Enter your secret number (1 to 1000): ");
        if (scanf("%d", &secret) != 1 || secret < 1 || secret > 1000) {
            puts("Invalid secret number.");
            return 1;
        }

        puts("> : your number is higher than my guess");
        puts("< : your number is lower than my guess");
        puts("= : my guess is correct");

        while (left <= right) {
            int guess = (left + right) / 2;
            char answer;
            char expected;
            attempts++;

            // Use the secret only to check the player's reply.
            if (secret > guess) {
                expected = '>';
            } else if (secret < guess) {
                expected = '<';
            } else {
                expected = '=';
            }

            printf("My guess is %d. Enter >, < or =: ", guess);

            for (;;) {
                if (scanf(" %c", &answer) != 1) {
                    return 1;
                }

                if (answer == expected) {
                    break;
                }

                printf("Invalid or incorrect reply. Try again: ");
            }

            if (answer == '=') {
                printf("I guessed your number: %d!\n", guess);
                break;
            }

            if (answer == '>') {
                left = guess + 1;
            } else {
                right = guess - 1;
            }
        }
    }

    printf("Number of attempts: %d\n", attempts);
    return 0;
}