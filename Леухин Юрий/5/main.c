#include <stdio.h>
#include <stdbool.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>


typedef struct {
    char name[260];
    long long size;
} File;


int load_files(char path[], File files[]) {
    struct dirent *entry;
    struct stat info;
    DIR *dir = opendir(path);
    int count = 0;

    if(dir == NULL) {
        printf("Cannot open directory.\n");
        return -1;
    }

    while((entry = readdir(dir)) != NULL && count < 1000) {
        char full_path[520];
        int j = 0;

        while(entry->d_name[j] != '\0' && j < 259) {
            files[count].name[j] = entry->d_name[j];
            j++;
        }
        files[count].name[j] = '\0';

        if(entry->d_name[j] != '\0') continue;

        sprintf(full_path, "%s/%s", path, files[count].name);

        if(stat(full_path, &info) == 0 && S_ISREG(info.st_mode)) {
            files[count].size = info.st_size;
            count++;
        }
    }

    closedir(dir);
    return count;
}


bool in_wrong_order(File a, File b, int order) {
    if(order == 1) return a.size > b.size;
    return a.size < b.size;
}


void swap_files(File *a, File *b) {
    File temp = *a;
    *a = *b;
    *b = temp;
}


void bubble_sort(File files[], int count, int order) {
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(in_wrong_order(files[j], files[j + 1], order)) {
                swap_files(&files[j], &files[j + 1]);
            }
        }
    }
}


void selection_sort(File files[], int count, int order) {
    for(int i = 0; i < count - 1; i++) {
        int best = i;

        for(int j = i + 1; j < count; j++) {
            if(in_wrong_order(files[best], files[j], order)) best = j;
        }

        if(best != i) swap_files(&files[i], &files[best]);
    }
}


void insertion_sort(File files[], int count, int order) {
    for(int i = 1; i < count; i++) {
        File current = files[i];
        int j = i - 1;

        while(j >= 0 && in_wrong_order(files[j], current, order)) {
            files[j + 1] = files[j];
            j--;
        }

        files[j + 1] = current;
    }
}


void show_files(File files[], int count) {
    printf("\nName | Size (bytes)\n");

    for(int i = 0; i < count; i++) {
        printf("%s | %lld\n", files[i].name, files[i].size);
    }
}


void sort_files(File files[], int count) {
    int method, order;

    printf("\n1 - bubble sort\n");
    printf("2 - selection sort\n");
    printf("3 - insertion sort\n");
    printf("0 - menu\n");
    printf("Choose method: ");

    if(scanf("%d", &method) != 1) return;
    if(method < 1 || method > 3) return;

    printf("1 - ascending, 2 - descending: ");
    if(scanf("%d", &order) != 1 || order < 1 || order > 2) return;

    clock_t start = clock();

    if(method == 1) bubble_sort(files, count, order);
    else if(method == 2) selection_sort(files, count, order);
    else insertion_sort(files, count, order);

    clock_t finish = clock();
    double seconds = (double)(finish - start) / CLOCKS_PER_SEC;

    show_files(files, count);
    printf("\nSorting time: %.6f seconds\n", seconds);
}


int main() {
    File files[1000];
    char path[260];
    int count = -1, command;

    while(true) {
        printf("\n=== FILE MANAGER ===\n");
        printf("1 - choose directory\n");
        printf("2 - sort files\n");
        printf("3 - show files\n");
        printf("0 - exit\n");
        printf("Your choice: ");

        if(scanf("%d", &command) != 1) {
            int ch = getchar();
            while(ch != '\n' && ch != EOF) ch = getchar();
            if(ch == EOF) return 0;
            printf("invalid input\n");
            continue;
        }

        switch(command) {
        case 1:
            printf("Enter directory path: ");
            if(scanf(" %259[^\n]", path) != 1) return 0;
            count = load_files(path, files);
            if(count >= 0) printf("Files found: %d\n", count);
            break;

        case 2:
            if(count < 0) printf("Choose a directory first.\n");
            else sort_files(files, count);
            break;

        case 3:
            if(count < 0) printf("Choose a directory first.\n");
            else show_files(files, count);
            break;

        case 0:
            return 0;

        default:
            printf("invalid input\n");
        }
    }
}
