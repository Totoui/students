#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Очищаем остаток строки в буфере ввода */
void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Проверяем: длина n, только цифры и без повторов */
int has_unique_digits(const char *s, int n) {
    int used[10] = {0};
    int i;

    if ((int)strlen(s) != n) {
        return 0;
    }

    for (i = 0; i < n; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return 0;
        }
        int d = s[i] - '0';
        if (used[d]) {
            return 0;
        }
        used[d] = 1;
    }

    return 1;
}

/* Генерируем загаданное число с уникальными цифрами */
void generate_secret(char *secret, int n) {
    int digits[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int i, j, tmp;

    for (i = 9; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = digits[i];
        digits[i] = digits[j];
        digits[j] = tmp;
    }

    /* Убираем ведущий ноль, чтобы число выглядело как n-значное */
    if (digits[0] == 0) {
        for (i = 1; i < 10; i++) {
            if (digits[i] != 0) {
                tmp = digits[0];
                digits[0] = digits[i];
                digits[i] = tmp;
                break;
            }
        }
    }

    for (i = 0; i < n; i++) {
        secret[i] = (char)('0' + digits[i]);
    }
    secret[n] = '\0';
}

/* Считаем быков (совпала цифра и позиция) и коров (цифра есть в другом месте) */
void count_bulls_and_cows(const char *secret, const char *guess, int n, int *bulls, int *cows) {
    int i, j;
    *bulls = 0;
    *cows = 0;

    for (i = 0; i < n; i++) {
        if (guess[i] == secret[i]) {
            (*bulls)++;
        } else {
            for (j = 0; j < n; j++) {
                if (i != j && guess[i] == secret[j]) {
                    (*cows)++;
                    break;
                }
            }
        }
    }
}

int main(void) {
    int n = 0;
    char secret[16];
    char guess[64];
    int bulls = 0;
    int cows = 0;
    int attempts = 0;

    srand((unsigned int)time(NULL));

    printf("Bulls and Cows\n");
    while (1) {
        printf("Choose length n (2..5): ");
        if (scanf("%d", &n) != 1) {
            printf("Invalid input.\n");
            clear_line();
            continue;
        }
        clear_line();
        if (n >= 2 && n <= 5) {
            break;
        }
        printf("n must be between 2 and 5.\n");
    }

    generate_secret(secret, n);
    printf("I picked an %d-digit number with unique digits.\n", n);

    while (1) {
        printf("Your guess: ");
        if (scanf("%63s", guess) != 1) {
            clear_line();
            continue;
        }
        clear_line();

        if (!has_unique_digits(guess, n)) {
            printf("Enter exactly %d unique digits.\n", n);
            continue;
        }

        attempts++;
        count_bulls_and_cows(secret, guess, n, &bulls, &cows);

        if (bulls == n) {
            printf("You guessed it! Secret: %s, attempts: %d\n", secret, attempts);
            break;
        }

        printf("Bulls: %d, Cows: %d\n", bulls, cows);
    }

    return 0;
}