#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int mode;
    int secret_number, guess;
    int attempts = 0;

    
    srand((unsigned int)time(NULL));

    printf("=== 'Guess the Number' game ===\n");
    printf("Select a mode:\n");
    printf("1 - The program thinks of a number (you guess it)\n");
    printf("2 - You think of a number (the program guesses it)\n");
    printf("Your choice: ");
    
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Error: invalid mode. Enter 1 or 2.\n");
        return 1;
    }

    if (mode == 1) {
        
        secret_number = rand() % 1000 + 1;
        printf("\n--- Mode 1 ---\n");
        printf("I have thought of a number from 1 to 1000. Try to guess it!\n");

        while (1) {
            printf("Enter your option: ");
            if (scanf("%d", &guess) != 1) {
                printf("Please enter only whole numbers.\n");
                while (getchar() != '\n');
                continue;
            }
            attempts++;

            if (guess < secret_number) {
                printf("The guessed number is greater.\n");
            } else if (guess > secret_number) {
                printf("The guessed number is smaller.\n");
            } else {
                printf("You guessed it! This is the secret number. %d.\n", secret_number);
                break;
            }
        }
        printf("Number of attempts: %d\n", attempts);

    } else if (mode == 2) {
        int low = 1, high = 1000;
        
        printf("\n--- Mode 2 ---\n");
        printf("Think of a number from 1 to 1000.\n");
        printf("I will suggest options, and you respond:\n");
        printf("  '>'  if the guessed number is greater than the proposed one\n");
        printf("  '<'  if the guessed number is less than the proposed one\n");
        printf("  '='  if I guessed right\n");

        while (low <= high) {
            guess = low + (high - low) / 2; 
            attempts++;

            printf("Attempt %d. You have guessed the number %d? (>, <, =): ", attempts, guess);
            
            char answer;
            scanf(" %c", &answer);

            if (answer == '=') {
                printf("Hurray! I guessed the number that was thought of %d!\n", guess);
                break;
            } else if (answer == '>') {
                low = guess + 1;
            } else if (answer == '<') {
                high = guess - 1;
            } else {
                printf("Invalid input! Please use only '>', '<' или '='.\n");
                attempts--;
            }
        }

        if (low > high) {
            printf("It seems you have given contradictory answers, and there are no more numbers in the range from 1 to 1000 left.\n");
        }
        printf("Number of attempts: %d\n", attempts);
    }

    return 0;
}
