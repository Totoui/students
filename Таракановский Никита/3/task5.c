#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int n;
    int secret[5], guess[5];
    int attempts = 0;
    int bulls, cows;
    int valid;
    srand(time(NULL));
    printf("Игра Быки и коровы\n");
    printf("Выберите длину числа (от 2 до 5): ");
    scanf("%d", &n);
    if (n < 2 || n > 5) {
        printf("Длина числа должна быть от 2 до 5.\n");
        return 1;
    }
    do {
        valid = 1;
        for (int i = 0; i < n; i++) {
            secret[i] = rand() % 10;
        }
        if (secret[0] == 0) {
            valid = 0;
        }
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (secret[i] == secret[j]) {
                    valid = 0;
                }
            }
        }
    } while (!valid);
    printf("\nКомпьютер загадал число из %d цифр.\n", n);
    while (1) {
        int number;
        int temp;
        printf("\nВведите число: ");
        scanf("%d", &number);
        temp = number;
        int length = 0;
        while (temp > 0) {
            length++;
            temp /= 10;
        }
        if (number < 0 || length != n) {
            printf("Введите %d-значное число.\n", n);
            continue;
        }
        temp = number;
        for (int i = n - 1; i >= 0; i--) {
            guess[i] = temp % 10;
            temp /= 10;
        }
        valid = 1;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (guess[i] == guess[j]) {
                    valid = 0;
                }
            }
        }
        if (!valid) {
            printf("Цифры не повторяются\n");
            continue;
        }
        attempts++;
        bulls = 0;
        cows = 0;
        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            }
            else {
                for (int j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                    }
                }
            }
        }
        printf("Быки: %d\n", bulls);
        printf("Коровы: %d\n", cows);
        if (bulls == n) {
            printf("\nВы угадали\n");
            printf("Количество попыток: %d\n", attempts);
            break;
        }
    }
    return 0;
}