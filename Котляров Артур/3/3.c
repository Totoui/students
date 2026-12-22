#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>


int main() {
    srand(time(NULL));

    int n;
    printf("Vvedito kolichestvo cifr(2 - 5): ");
    if (scanf("%d", &n) != 1 || (n < 2) || (n > 5)) {
        printf("Nevernaya dlina\n");
        return 0;
    }
    
    int flag[10] = {0};
    int number[n];
    number[0] = rand() % 9 + 1;
    flag[number[0]] = 1;
    

    for (int i = 1; i < n; i++) {
        int digit;
        do {
            digit = rand() % 10;
        } while (flag[digit] == 1);

        number[i] = digit;
        flag[digit] = 1;
    }


    
    
    
    
    int bulls = 0;
    int cows = 0;
    int is_equal = 1;
    int choice;
    printf("Vibirete rejim: 1 - opened, 2 - closed: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 2) {
        printf("Neverniy simvol!\n");
        return 0;
    }


    char answer[20];
        printf("Chislo zagadano(length = n), poprobuite ugadat\n");

    int valid = 1;
    switch(choice) {
        case 1:{
            do {
                do {
                    valid = 1;
                    scanf("%19s", answer);
                    for (int i = 0; i < strlen(answer); i++) {
                        if (answer[i] < '0' || answer[i] > '9') {
                            printf("Vveden neverniy simvol!\n");
                            valid = 0;
                            break;
                        }
                    }

                    if (strlen(answer) != n) {
                        printf("Dlina chisla drugaya! Vvedite %d cifr:\n", n);
                        valid = 0;
                        break;
                    }
                } while (!valid);

                for (int i = 0; i < n; i++) {
                    if (flag[answer[i] - '0'] == 1 && (answer[i] - '0') != number[i]) {
                        flag[answer[i] - '0'] = 2;
                    } else if ((answer[i] - '0') == number[i]) {
                        flag[answer[i] - '0'] = 3;
                    } else {
                        continue;
                    }
                }
                for (int i = 0; i < 10; i++) {
                    if (flag[i] == 2) {
                        printf("%d - is cow\n", i);
                    } else if (flag[i] == 3) {
                        printf("%d - is bull\n", i);
                    }
                } 

                for (int i = 0; i < 10; i++) {
                    if (flag[i] > 1) {
                        flag[i] = 1;
                    }
                }
                
                is_equal = 1;
                for (int i = 0; i < n; i++) {
                if((answer[i] - '0') != number[i]) {
                    is_equal = 0;
                    break;
                    }
                }

            }  while (is_equal != 1);
            break;
        }
        case 2: {
            do {
                do {
                    bulls = 0;
                    cows = 0;
                    valid = 1;
                    scanf("%19s", answer);
                    
                    for (int i = 0; i < strlen(answer); i++) {
                        if (answer[i] < '0' || answer[i] > '9') {
                            printf("Vveden neverniy simvol!\n");
                            valid = 0;
                            break;
                        }
                    }

                    if (strlen(answer) != n) {
                        printf("Dlina chisla drugaya! Vvedite %d cifr:\n", n);
                        valid = 0;
                        break;
                    }

                } while (!valid);

                for (int i = 0; i < n; i++) {
                    if (flag[answer[i] - '0'] == 1 && (answer[i] - '0') != number[i]) {
                        flag[answer[i] - '0'] = 2;
                    } else if ((answer[i] - '0') == number[i]) {
                        flag[answer[i] - '0'] = 3;
                    } else {
                        continue;
                    }
                }
                for (int i = 0; i < 10; i++) {
                    if (flag[i] == 2) {
                        cows++;
                    } else if (flag[i] == 3) {
                        bulls++;
                    }
                } 
                printf("Bulls: %d, Cows: %d\n", bulls, cows);

                

                for (int i = 0; i < 10; i++) {
                    if (flag[i] > 1) {
                        flag[i] = 1;
                    }
                }

            }  while (bulls != n);
            break;
        }

    }


    printf("Congratultions!");
    return 0;

}