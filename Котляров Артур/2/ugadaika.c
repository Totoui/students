#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char* word(int n) {
    if ((n % 100) > 10 && (n % 100) < 15) {
        return "Popytok";
    }
    if (n % 10 == 1) { 
        return "Popytku";
    } else if ((n % 10 == 2) || (n % 10 == 3) || (n % 10 == 4)) {
        return "Popytki";
    } else {
        return "Popytok";
    }
}

int user(int r) {
    int x = -1;
    int n = 1;
    while (x != r) {
        printf("Vvedite celoe chislo ot 1 do 1000 = ");
        if (scanf("%d", &x) != 1) {
            printf("Oshibka! Nuzhno vvesti imenno chislo.\n");
            while (getchar() != '\n'); 
            continue;
        }
        
        if (x < r) {
            printf("Zagadannoe chislo bolshe\n");
            n += 1;
        } else if (x > r) {
            printf("Zagadannoe chislo menshe\n");
            n += 1;
        } else {
            printf("Vy ugadali za %d %s\n", n, word(n));
            return 1;
        }
    }
    return 0;
}

int comp_choice(int y) {
    char ch;
    int low = 1;
    int high = 1000;
    int n;
    int attempts = 0;

    while (low <= high) {
        n = (low + high) / 2;
        attempts++;
        
        printf("Vashe chislo bolshe / menshe / ravno %d ? (Vvedite '<', '>', '=')\n", n);
        scanf(" %c", &ch);

        if (ch == '=') {
            if (n == y) {
                printf("%d eto i est vashe chislo! Kompyuter ugadal za %d %s\n", n, attempts, word(attempts));
                return 1;
            } else {
                printf("Ne obmanyvayte, vy zagadali drugoe chislo! Poprobuyte esche raz.\n");
                attempts--;
            }
        } else if (ch == '<') {
            high = n - 1;
        } else if (ch == '>') {
            low = n + 1;
        } else {
            printf("Ne tot simvol! Poprobuyte esche raz dlya etogo zhe chisla.\n");
            attempts--; 
        }
    }
    printf("Pohozhe, vy podskazyvali neverno, poetomu chislo ne naydeno :(\n");
    return 0;
}

int main() {
    srand((unsigned int)(time(NULL)));
    int x;
    int y;

    printf("Vyberite rezhim 1 ili 2 (1 - ugadyvaet igrok, 2 - kompyuter)\n");
    if (scanf("%d", &x) == 1) {
        if (x == 1) {
            user(rand() % 1000 + 1);
        } else if (x == 2) {
            printf("Pozhaluysta, vvedite celoe chislo, kotoroe hotite zagadat (ot 1 do 1000): ");
            if (scanf("%d", &y) == 1 && y >= 1 && y <= 1000) {
                comp_choice(y);
            } else {
                printf("Chislo dolzhno byt v diapazone ot 1 do 1000!\n");
            }
        } else {
            printf("Uvy, eto ni odin i ni dva :3\n");
        }
    }
    return 0;
}
