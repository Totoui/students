#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void play_mode_1(void) {
    int secret = rand() % 1000 + 1;
    int guess = 0;
    int tries = 0;

    printf("Mode 1: guess the number (1..1000).\n");
    while (1) {
        printf("Your guess: ");
        if (scanf("%d", &guess) != 1) {
            printf("Invalid input.\n");
            clear_line();
            continue;
        }
        tries++;

        if (guess < secret) {
            printf("Secret number is greater.\n");
        } else if (guess > secret) {
            printf("Secret number is smaller.\n");
        } else {
            printf("Guessed! Attempts: %d\n", tries);
            break;
        }
    }
}

void play_mode_2(void) {
    int low = 1;
    int high = 1000;
    int tries = 0;
    char ans = 0;

    printf("Mode 2: think of a number (1..1000).\n");
    printf("Answer '>' (greater), '<' (smaller), or '=' (equal).\n");

    while (low <= high) {
        int mid = (low + high) / 2;
        tries++;

        printf("Attempt %d: %d? ", tries, mid);
        if (scanf(" %c", &ans) != 1) {
            clear_line();
            continue;
        }

        if (ans == '=') {
            printf("Guessed! Attempts: %d\n", tries);
            return;
        } else if (ans == '>') {
            low = mid + 1;
        } else if (ans == '<') {
            high = mid - 1;
        } else {
            printf("Use only '>', '<', or '='.\n");
            tries--;
        }
    }

    printf("Contradictory answers.\n");
}

int main(void) {
    int mode = 0;

    srand((unsigned int)time(NULL));

    while (1) {
        printf("\n1 - you guess\n");
        printf("2 - computer guesses\n");
        printf("0 - exit\n");
        printf("Choose mode: ");

        if (scanf("%d", &mode) != 1) {
            printf("Invalid input.\n");
            clear_line();
            continue;
        }

        if (mode == 0) {
            break;
        } else if (mode == 1) {
            play_mode_1();
        } else if (mode == 2) {
            play_mode_2();
        } else {
            printf("Unknown mode.\n");
        }
    }

    return 0;
}