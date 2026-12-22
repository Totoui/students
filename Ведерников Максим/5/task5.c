#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_FILES 1000
#define FILE_NAME_LENGTH 260
#define PATH_LENGTH 1400

typedef struct {
    char name[FILE_NAME_LENGTH];
    long long size;
} FileInfo;

static void bubble_sort(FileInfo files[], int count, int descending) {
    for (int i = 0; i < count - 1; i++) {
        int swapped = 0;

        for (int j = 0; j < count - i - 1; j++) {
            int out_of_order = descending
                ? files[j].size < files[j + 1].size
                : files[j].size > files[j + 1].size;

            if (out_of_order) {
                FileInfo temporary = files[j];
                files[j] = files[j + 1];
                files[j + 1] = temporary;
                swapped = 1;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

int main(void) {
    char directory_path[1024];
    char file_path[PATH_LENGTH];
    FileInfo files[MAX_FILES];
    int file_count = 0;

    printf("Enter the directory path: ");
    if (fgets(directory_path, sizeof(directory_path), stdin) == NULL) {
        printf("Could not read the path.\n");
        return 1;
    }

    size_t path_length = strlen(directory_path);
    if (path_length > 0 && directory_path[path_length - 1] == '\n') {
        directory_path[--path_length] = '\0';
    } else if (path_length == sizeof(directory_path) - 1) {
        printf("The path is too long.\n");
        return 1;
    }
    if (path_length > 0 && directory_path[path_length - 1] == '\r') {
        directory_path[--path_length] = '\0';
    }

    DIR *directory = opendir(directory_path);
    if (directory == NULL) {
        perror("Could not open directory");
        return 1;
    }

    struct dirent *entry;
    struct stat file_status;
    int too_many_files = 0;

    while ((entry = readdir(directory)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        size_t length = strlen(directory_path);
        const char *separator = length > 0 &&
            (directory_path[length - 1] == '/' || directory_path[length - 1] == '\\')
            ? ""
            : "/";

        int path_result = snprintf(file_path, sizeof(file_path), "%s%s%s",
                                   directory_path, separator, entry->d_name);
        if (path_result < 0 || (size_t)path_result >= sizeof(file_path)) {
            fprintf(stderr, "Path is too long for: %s\n", entry->d_name);
            continue;
        }

        if (stat(file_path, &file_status) != 0) {
            perror(file_path);
            continue;
        }
        if (!S_ISREG(file_status.st_mode)) {
            continue;
        }

        if (file_count == MAX_FILES) {
            too_many_files = 1;
            break;
        }

        snprintf(files[file_count].name, sizeof(files[file_count].name),
                 "%s", entry->d_name);
        files[file_count].size = (long long)file_status.st_size;
        file_count++;
    }
    closedir(directory);

    if (too_many_files) {
        printf("Only the first %d files will be shown.\n", MAX_FILES);
    }
    if (file_count == 0) {
        printf("No files found in the directory.\n");
        return 0;
    }

    while (1) {
        int order;
        printf("\n1. Sort by size, ascending\n");
        printf("2. Sort by size, descending\n");
        printf("0. Exit\n");
        printf("Choose a method: ");

        if (scanf("%d", &order) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        if (order == 0) {
            break;
        }
        if (order != 1 && order != 2) {
            printf("Choose 1, 2, or 0.\n");
            continue;
        }

        clock_t start = clock();
        bubble_sort(files, file_count, order == 2);
        double sorting_time = (double)(clock() - start) / CLOCKS_PER_SEC;

        printf("\nSorted files:\n");
        for (int i = 0; i < file_count; i++) {
            printf("%s - %lld bytes\n", files[i].name, files[i].size);
        }
        printf("Sorting time: %.6f seconds\n", sorting_time);
    }

    return 0;
}
