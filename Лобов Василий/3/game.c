#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int compare(int* orig, int* candidate, int len,
    int* cows, int* bulls)
{
    *cows = 0;
    *bulls = 0;

    for (int i = 0; i < len; i++) {
        
        if (orig[i] == candidate[i]) {
            (*bulls)++;
            continue;
        }

        for (int j = 0; j < len; j++) {
            if (orig[i] == candidate[j]) {
                (*cows)++;
                break;
            }            
        }
    }

    return *bulls == len;
}

void generate(int* orig, int len) {
    int used[10] = {0};

    for (int i = 0; i < len; i++) {
        int d;
        do {
            d = rand() % 10;
        } while (used[d]);

        used[d] = 1;
        orig[i] = d;
    }
}

int read_digits(int *candidate, int len) {
    int count = 0;
    int valid = 1;
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (count == 0 && isspace((unsigned char)ch)) {
            continue;
        }

        if (count < len) {
            if (isdigit((unsigned char)ch)) {
                candidate[count++] = ch - '0';
            } else {
                valid = 0;
            }
        }
    }

    return valid && (count == len);
}

int main()
{
    srand((unsigned int)time(NULL)); 

    int len = 0;
    int orig[6] = {0};
    int l[1] = {0};
    printf("Input the lenght: ");
    if(read_digits(l, 1) == 0) {
        printf("Error input!\n");
        return 1;
    }

    len = l[0];

    if (len < 2 || 5 < len) {
        printf("Error: wrong length\n");
        return 1;
    }

    generate(orig, len);

//    for (int i = 0; i < len; i++)
//        printf("%d", orig[i]);
//    printf("\n");

    for(;;) {
        int candidate[6] = {0};
        int cows = 0;
        int bulls = 0;

        printf("Please guess number (length: %d): ", len);

        if(read_digits(candidate, len) == 0) {
            printf("Error input!\n");
            continue;
        }

        if (compare(orig, candidate, len, &cows, &bulls)) {
            printf("You're right!!!\n");
            break;
        }

        printf("cows: %d\nbulls: %d\n\n", cows, bulls);
    }

    return 0;
}