#include <stdio.h>
#include <string.h>
#include <io.h>
#include <time.h>
int main() {
    char papka[200];
    char poisk[210];
    char imena[100][260];
    long razmer[100];
    int skolko = 0;
    printf("Enter folder path (e.g. C:\\Windows): ");
    scanf_s("%s", papka, 200);
    strcpy_s(poisk, 210, papka);
    strcat_s(poisk, 210, "\\*");
    struct _finddata_t fail;
    intptr_t nomer = _findfirst(poisk, &fail);
    if (nomer == -1) {
        printf("Folder not found!\n");
        return 0;
    }
    do {
        if (!(fail.attrib & _A_SUBDIR) && skolko < 100) {
            strcpy_s(imena[skolko], 260, fail.name);
            razmer[skolko] = fail.size;
            skolko++;
        }
    } while (_findnext(nomer, &fail) == 0);
    _findclose(nomer);
    int vybor = 0;
    while (vybor != 3) {
        printf("\nFiles found: %d\n", skolko);
        printf("1. Bubble sort (ascending)\n");
        printf("2. Selection sort (descending)\n");
        printf("3. Exit\n");
        printf("Choose sort method: ");
        scanf_s("%d", &vybor);

        if (vybor == 1) {
            clock_t nachalo = clock();
            for (int i = 0; i < skolko - 1; i++) {
                for (int j = 0; j < skolko - i - 1; j++) {
                    if (razmer[j] > razmer[j + 1]) {
                        long temp_razmer = razmer[j];
                        razmer[j] = razmer[j + 1];
                        razmer[j + 1] = temp_razmer;

                        char temp_imya[260];
                        strcpy_s(temp_imya, 260, imena[j]);
                        strcpy_s(imena[j], 260, imena[j + 1]);
                        strcpy_s(imena[j + 1], 260, temp_imya);
                    }
                }
            }
            clock_t konec = clock();
            double vremya = (double)(konec - nachalo) / CLOCKS_PER_SEC;
            printf("\n--- Sorted list (ascending) ---\n");
            for (int i = 0; i < skolko; i++) {
                printf("%s - %ld bytes\n", imena[i], razmer[i]);
            }
            printf("Sort time: %.6f sec\n", vremya);
        }
        else if (vybor == 2) {
            clock_t nachalo = clock();
            for (int i = 0; i < skolko - 1; i++) {
                int max_i = i;
                for (int j = i + 1; j < skolko; j++) {
                    if (razmer[j] > razmer[max_i]) {
                        max_i = j;
                    }
                }
                long temp_razmer = razmer[i];
                razmer[i] = razmer[max_i];
                razmer[max_i] = temp_razmer;

                char temp_imya[260];
                strcpy_s(temp_imya, 260, imena[i]);
                strcpy_s(imena[i], 260, imena[max_i]);
                strcpy_s(imena[max_i], 260, temp_imya);
            }

            clock_t konec = clock();
            double vremya = (double)(konec - nachalo) / CLOCKS_PER_SEC;
            printf("\n--- Sorted list (descending) ---\n");
            for (int i = 0; i < skolko; i++) {
                printf("%s - %ld bytes\n", imena[i], razmer[i]);
            }
            printf("Sort time: %.6f sec\n", vremya);
        }
    }
    return 0;
}
}
