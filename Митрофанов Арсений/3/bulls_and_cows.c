#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, j, bulls, cows, attempts = 0;
    int used[10] = {0};
    char secret[6], guess[6];

    do {
        printf("Enter length of number (from 2 to 5): ");
        scanf("%d", &n);
    } while (n < 2 || n > 5);

    for (i = 0; i < n; i++) {
        do {
            secret[i] = '0' + rand() % 10;
        } while (used[secret[i] - '0']);
        used[secret[i] - '0'] = 1;
    }
    secret[n] = '\0';

    printf("Computer guessed a number\n");

    do {
        do {
            printf("Enter a number: ");
            scanf("%5s", guess);

            for (i = 0; i < 10; i++) {
                used[i] = 0;
            }

            for (i = 0; i < n; i++) {
                if (guess[i] < '0' || guess[i] > '9' || used[guess[i] - '0']) {
                    break;
                }
                used[guess[i] - '0'] = 1;
            }

            if (i != n || guess[n] != '\0') {
                printf("Error: enter %d different digits\n", n);
            }
        } while (i != n || guess[n] != '\0');

        bulls = 0;
        cows = 0;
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
        printf("Bulls: %d, Cows: %d\n", bulls, cows);
    } while (bulls != n);

    printf("You guessed number %s in %d attempts\n", secret, attempts);
    return 0;
}
