#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {
    int n, i, j;
    int attempts = 0;
    char secret[6];
    char guess[100];

    printf("Choose the number length (2-5): ");
    if (scanf("%d", &n) != 1 || n < 2 || n > 5) {
        printf("Invalid length.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    for (i = 0; i < n; i++) {
        int unique;

        do {
            secret[i] = (char)('0' + rand() % 10);
            unique = secret[i] != '0' || i != 0;

            for (j = 0; j < i; j++) {
                if (secret[i] == secret[j]) {
                    unique = 0;
                }
            }
        } while (!unique);
    }
    secret[n] = '\0';

    while (1) {
        int bulls = 0;
        int cows = 0;
        int valid = 1;

        printf("Enter a %d-digit number with different digits: ", n);
        if (scanf("%99s", guess) != 1) {
            printf("\nInput ended.\n");
            return 1;
        }

        if ((int)strlen(guess) != n || guess[0] == '0') {
            valid = 0;
        }

        for (i = 0; i < n && valid; i++) {
            if (guess[i] < '0' || guess[i] > '9') {
                valid = 0;
            }

            for (j = 0; j < i; j++) {
                if (guess[i] == guess[j]) {
                    valid = 0;
                }
            }
        }

        if (!valid) {
            printf("Enter exactly %d different digits; the first digit cannot be 0.\n", n);
            continue;
        }

        for (i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            } else {
                for (j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                    }
                }
            }
        }

        attempts++;
        printf("Cows: %d, bulls: %d.\n", cows, bulls);

        if (bulls == n) {
            printf("You guessed the number in %d attempts!\n", attempts);
            break;
        }
    }

    return 0;
}
