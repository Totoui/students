#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <time.h>


struct FileInfo {
    char name[260];
    long long size;
};


void bubble_sort(struct FileInfo* list, int count, int is_descending) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int need_swap = is_descending ? (list[j].size < list[j+1].size) : (list[j].size > list[j+1].size);
            if (need_swap) {
                struct FileInfo temp = list[j];
                list[j] = list[j+1];
                list[j+1] = temp;
            }
        }
    }
}


void quick_sort(struct FileInfo* list, int left, int right, int is_descending) {
    if (left >= right) return;
    
    int i = left;
    int j = right;
    long long pivot = list[(left + right) / 2].size;


    while (i <= j) {
        if (is_descending) {
            while (list[i].size > pivot) i++;
            while (list[j].size < pivot) j--;
        } else {
            while (list[i].size < pivot) i++;
            while (list[j].size > pivot) j--;
        }
    


        if (i<=j) {
            struct FileInfo temp = list[i];
            list[i] = list[j];
            list[j] = temp;
            i++;
            j--;
        }
    }
    if (left < j) quick_sort(list, left, j, is_descending);
    if (i < right) quick_sort(list, i, right, is_descending);
}



int main() {
    
    int capacity = 1;
    int count = 0;

    struct _finddata_t file_info;

    char path[260];
    printf("Vvedite put - \n");
    scanf("%259s", path);


    char search_path[270];
    sprintf(search_path, "%s\\*.*", path);

    struct FileInfo* list = (struct FileInfo*)malloc(capacity*sizeof(struct FileInfo));

    intptr_t han = _findfirst(search_path, &file_info);

    if (han == -1) {
        printf("Papka pusta ili ne naidena\n");
        free(list);
        return 0;
    } else {
        do {

            if (file_info.attrib & _A_SUBDIR) {
                continue;
            }
            
            if ( count >= capacity ) {
                capacity *= 2;
                list = (struct FileInfo*)realloc(list, capacity*sizeof(struct FileInfo));
            }

            strcpy(list[count].name, file_info.name);
            list[count].size = file_info.size;  

            count ++;
        } while (_findnext(han, &file_info) == 0);
    

    _findclose(han);
    }

    if (count == 0) {
        printf("Faylov v papke ne naydeno\n");
        free(list);
        return 0;
    }


    size_t weight = count * sizeof(struct FileInfo);
    struct FileInfo* worker = (struct FileInfo*)malloc(weight);

    int choice;
    char ans;
    int is_descending;


    do {
        memcpy(worker, list, weight);

        printf("Sortirovka: 1 - is descending, 0 - is ascending\n");
        if (scanf("%d", &is_descending) != 1 || (is_descending != 0 && is_descending != 1)) {
            printf("Neverniy simvol \n");
            break;
        }

        printf("Vibirite sortirovku 1 - bubble, quick - 0:\n");
        if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 0)) {
            printf("Neverniy simvol\n");
            break;
        }

        clock_t start = clock();
        if (choice == 1) {
            bubble_sort(worker, count, is_descending);
        } else {
            quick_sort(worker, 0 , count - 1, is_descending);
        } 
        clock_t end = clock();

        double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

        for (int i = 0; i < count; i++) {
            printf("%s - name, %lld - size \n", worker[i].name, worker[i].size);
        }
        printf("Vremya sortirovki - %.12f\n", time_spent);

        printf("Do you want to do it again? y/n \n");
        if (scanf(" %c", &ans) != 1 || (ans != 'y' && ans != 'n')) {
            printf("Neverniy simvol\n");
            break;
        }
    } while (ans == 'y');

    free(list);
    free(worker);
    return 0;
}


