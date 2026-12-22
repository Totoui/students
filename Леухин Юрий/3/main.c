#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>


bool validate_number(int number, int n) {
    int digits[10] = {0};
    int count = 0;

    if(number < 1) return false;

    while(number > 0) {
        int digit = number % 10;

        if(digits[digit]) return false;

        digits[digit] = 1;
        count++;
        number /= 10;
    }

    return count == n;
}


int generate_number(int n) {
    int number;

    do {
        number = 0;

        for(int i = 0; i < n; i++) {
            int digit = i == 0 ? rand() % 9 + 1 : rand() % 10;
            number = number * 10 + digit;
        }
    } while(!validate_number(number, n));

    return number;
}


void count_bulls_and_cows(int secret, int guess, int n, int *bulls, int *cows) {
    int secret_digits[5], guess_digits[5];

    *bulls = 0;
    *cows = 0;

    for(int i = n - 1; i >= 0; i--) {
        secret_digits[i] = secret % 10;
        guess_digits[i] = guess % 10;
        secret /= 10;
        guess /= 10;
    }

    for(int i = 0; i < n; i++) {
        if(guess_digits[i] == secret_digits[i]) {
            (*bulls)++;
        } else {
            for(int j = 0; j < n; j++) {
                if(guess_digits[i] == secret_digits[j]) {
                    (*cows)++;
                    break;
                }
            }
        }
    }
}


void show_rules() {
    printf("\n=== RULES ===\n");
    printf("Choose a number length from 2 to 5.\n");
    printf("The computer chooses a number with unique digits.\n");
    printf("Enter a number of the same length with unique digits.\n");
    printf("A bull is a correct digit in the correct position.\n");
    printf("A cow is a correct digit in a different position.\n");
    printf("Guess all digits to win.\n");
    printf("Enter 0 during the game to return to the menu.\n");
    printf("Enter q at any time to exit.\n");
}


bool play_game() {
    int n, secret, guess;
    int bulls, cows, attempts = 0;

    while(true) {
        printf("\nEnter the number length (2-5, 0 - menu, q - exit): ");
        if(scanf("%d", &n) != 1) {
            int ch = getchar();
            int first = ch;
            while(ch != '\n' && ch != EOF) ch = getchar();
            if(first == 'q' || first == 'Q' || first == EOF) return false;
            printf("invalid input\n");
            continue;
        }
        if(n == 0) return true;
        if(n >= 2 && n <= 5) break;

        printf("invalid input\n");
    }

    secret = generate_number(n);

    printf("\nThe computer has chosen a number.\n");

    while(true) {
        printf("\nEnter a %d-digit number (0 - menu, q - exit): ", n);
        if(scanf("%d", &guess) != 1) {
            int ch = getchar();
            int first = ch;
            while(ch != '\n' && ch != EOF) ch = getchar();
            if(first == 'q' || first == 'Q' || first == EOF) return false;
            printf("invalid input\n");
            continue;
        }
        if(guess == 0) return true;

        if(!validate_number(guess, n)) {
            printf("invalid input\n");
            continue;
        }

        attempts++;
        count_bulls_and_cows(secret, guess, n, &bulls, &cows);

        printf("bulls: %d\n", bulls);
        printf("cows: %d\n", cows);

        if(bulls == n) {
            printf("\nYou guessed the number!\n");
            printf("number of attempts: %d\n", attempts);
            break;
        }
    }

    return true;
}


int main() {
    srand(time(NULL));

    while(true) {
        printf("\n=== BULLS AND COWS ===\n");
        printf("1 - play\n");
        printf("2 - rules\n");
        printf("3 - exit\n");
        printf("Your choice: ");

        int command;

        if(scanf("%d", &command) != 1) {
            int ch = getchar();
            int first = ch;
            while(ch != '\n') ch = getchar();
            if(first == 'q' || first == 'Q') return 0;
            printf("invalid input\n");
            continue;
        }

        switch(command) {
        case 1:
            if(!play_game()) return 0;
            break;

        case 2:
            show_rules();
            break;

        case 3:
            printf("\nGoodbye!\n");
            return 0;

        default:
            printf("invalid input\n");
        }
    }
}
