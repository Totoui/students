#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int secret;
    int guess;
    int tries = 0;

    srand(time(NULL));
    secret = rand() % 1000 + 1; 

    printf("загадано число от 1 до 1000.\n");

    while (1) {
        printf("введи число: ");
        scanf("%d", &guess);
        tries++;

        if (guess == secret) {
            printf("число отгадано: %d\n", secret);
            printf("количество попыток: %d\n", tries);
            break;
        } else if (guess < secret) {
            printf("загаданное число больше.\n");
        } else {
            printf("загаданное число меньше.\n");
        }
    }

    return 0;
}