#include <stdio.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>

int main() {
    char papka[200];
    char polniy_put[500];
    char imena[100][260];
    long razmer[100];
    int skolko = 0;
    int i, j;
    int vsego_f = 0;

    printf("Enter folder path (e.g. . or /home/user): ");
    scanf("%s", papka);

    DIR *pap = opendir(papka);
    if (pap == NULL) {
        printf("Folder not found!\n");
        return 0;
    }

    struct dirent *zapis;
    struct stat infa;

    while ((zapis = readdir(pap)) != NULL) {
        if (skolko >= 100) {
            break;
        }
        vsego_f = vsego_f + 1;

        strcpy(polniy_put, papka);
        strcat(polniy_put, "/");
        strcat(polniy_put, zapis->d_name);

        int proverka = stat(polniy_put, &infa);
        if (proverka == 0) {
            if (S_ISREG(infa.st_mode)) {
                strcpy(imena[skolko], zapis->d_name);
                razmer[skolko] = infa.st_size;
                skolko = skolko + 1;
            }
        }
    }

    closedir(pap);

    int vybor = 0;
    int rabota = 1;

    while (rabota == 1) {
        printf("\nFiles found: %d\n", skolko);
        printf("1. Bubble sort (ascending)\n");
        printf("2. Selection sort (descending)\n");
        printf("3. Exit\n");
        printf("Choose sort method: ");
        scanf("%d", &vybor);

        if (vybor == 3) {
            rabota = 0;
        }
        else if (vybor == 1) {
            clock_t nachalo = clock();

            for (i = 0; i < skolko - 1; i++) {
                for (j = 0; j < skolko - i - 1; j++) {
                    if (razmer[j] > razmer[j + 1]) {
                        long vremen_r = razmer[j];
                        long vremen_r2 = razmer[j + 1];
                        razmer[j] = vremen_r2;
                        razmer[j + 1] = vremen_r;

                        char vremen_i[260];
                        char vremen_i2[260];
                        strcpy(vremen_i, imena[j]);
                        strcpy(vremen_i2, imena[j + 1]);
                        strcpy(imena[j], vremen_i2);
                        strcpy(imena[j + 1], vremen_i);
                    }
                }
            }

            clock_t konec = clock();
            double razn = (double)(konec - nachalo);
            double vremya = razn / CLOCKS_PER_SEC;

            printf("\n--- Sorted list (ascending) ---\n");
            for (i = 0; i < skolko; i++) {
                printf("%s - %ld bytes\n", imena[i], razmer[i]);
            }
            printf("Sort time: %.6f sec\n", vremya);
        }
        else if (vybor == 2) {
            clock_t nachalo = clock();

            for (i = 0; i < skolko - 1; i++) {
                int max_ind = i;
                for (j = i + 1; j < skolko; j++) {
                    if (razmer[j] > razmer[max_ind]) {
                        max_ind = j;
                    }
                }

                if (max_ind != i) {
                    long tmp = razmer[i];
                    razmer[i] = razmer[max_ind];
                    razmer[max_ind] = tmp;

                    char tmp_name[260];
                    strcpy(tmp_name, imena[i]);
                    strcpy(imena[i], imena[max_ind]);
                    strcpy(imena[max_ind], tmp_name);
                }
            }

            clock_t konec = clock();
            double vremya = (double)(konec - nachalo) / CLOCKS_PER_SEC;

            printf("\n--- Sorted list (descending) ---\n");
            for (i = 0; i < skolko; i++) {
                printf("%s - %ld bytes\n", imena[i], razmer[i]);
            }
            printf("Sort time: %.6f sec\n", vremya);
        }
    }

    return 0;
}
