#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <time.h>
#define MAX_FILES 1000
typedef struct {
    char name[MAX_PATH];
    unsigned long long size;
} FileInfo;
int readInt() {
    char buffer[50];
    fgets(buffer, sizeof(buffer), stdin);
    return atoi(buffer);
}
int getFiles(char path[], FileInfo files[]) {
    WIN32_FIND_DATAA data;
    HANDLE hFind;
    char searchPath[MAX_PATH];
    if (snprintf(searchPath, sizeof(searchPath),
                 "%s\\*", path) >= sizeof(searchPath)) {
        printf("Слишком длинный путь!\n");
        return -1;
    }
    hFind = FindFirstFileA(searchPath, &data);
    if (hFind == INVALID_HANDLE_VALUE) {
        printf("Не удалось открыть каталог!\n");
        return -1;
    }
    int count = 0;
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        if (count >= MAX_FILES) {
            printf("Достигнут лимит файлов: %d\n", MAX_FILES);
            break;
        }
        strcpy(files[count].name, data.cFileName);
        files[count].size =
            ((unsigned long long)data.nFileSizeHigh << 32) |
            data.nFileSizeLow;

        count++;
    } while (FindNextFileA(hFind, &data));
    FindClose(hFind);
    return count;
}
int compare(FileInfo a, FileInfo b, int ascending) {
    if (ascending) {
        return a.size < b.size;
    }
    else {
        return a.size > b.size;
    }
}
void selectionSort(FileInfo files[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;

        for (int j = i + 1; j < n; j++) {
            if (compare(files[j], files[best], ascending)) {
                best = j;
            }
        }
        if (best != i) {
            FileInfo temp = files[i];
            files[i] = files[best];
            files[best] = temp;
        }
    }
}
int partition(FileInfo files[], int low, int high,
              int ascending) {
    unsigned long long pivot = files[high].size;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        int condition;
        if (ascending) {
            condition = files[j].size <= pivot;
        }
        else {
            condition = files[j].size >= pivot;
        }
        if (condition) {
            i++;

            FileInfo temp = files[i];
            files[i] = files[j];
            files[j] = temp;
        }
    }
    FileInfo temp = files[i + 1];
    files[i + 1] = files[high];
    files[high] = temp;
    return i + 1;
}
void quickSort(FileInfo files[], int low, int high,
               int ascending) {
    if (low < high) {
        int pi = partition(files, low, high, ascending);
        quickSort(files, low, pi - 1, ascending);
        quickSort(files, pi + 1, high, ascending);
    }
}
void printFiles(FileInfo files[], int n) {
    printf("%-5s %-35s %15s\n", "№", "Имя файла", "Размер (байт)");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-35s %15llu\n",
               i + 1, files[i].name, files[i].size);
    }
    printf("Всего файлов: %d\n", n);
}
int main() {
    FileInfo files[MAX_FILES];
    char path[MAX_PATH];
    int count;
    int method;
    int order;
    clock_t start, end;
    double elapsed;
    printf("Введите путь к каталогу: ");
    if (fgets(path, sizeof(path), stdin) == NULL) {
        return 1;
    }
    path[strcspn(path, "\n")] = '\0';
    count = getFiles(path, files);
    if (count < 0) {
        return 1;
    }
    if (count == 0) {
        printf("В каталоге нет файлов.\n");
        return 0;
    }
    printf("\nНайдено файлов: %d\n", count);
    while (1) {
        printf("\nМЕНЮ:\n");
        printf("1. Сортировка выбором\n");
        printf("2. Быстрая сортировка\n");
        printf("3. Изменить каталог\n");
        printf("0. Выход\n");
        printf("\nВыберите действие: ");
        method = readInt();
        if (method == 0) {
            printf("Работа программы завершена.\n");
            break;
        }
        if (method == 3) {
            printf("Введите новый путь: ");
            if (fgets(path, sizeof(path), stdin) == NULL) {
                break;
            }
            path[strcspn(path, "\n")] = '\0';
            count = getFiles(path, files);
            if (count < 0) {
                printf("Не удалось загрузить новый каталог.\n");
            }
            else {
                printf("Найдено файлов: %d\n", count);
            }
            continue;
        }
        if (method != 1 && method != 2) {
            printf("Неверный пункт меню!\n");
            continue;
        }
        printf("\nНаправление сортировки:\n");
        printf("1. По возрастанию размера\n");
        printf("2. По убыванию размера\n");
        printf("Выберите направление: ");
        order = readInt();
        if (order != 1 && order != 2) {
            printf("Неверное направление сортировки!\n");
            continue;
        }
        start = clock();
        if (method == 1) {
            selectionSort(files, count, order == 1);
            printf("\nМетод: сортировка выбором\n");
        }
        else {
            quickSort(files, 0, count - 1, order == 1);
            printf("\nМетод: быстрая сортировка\n");
        }
        end = clock();
        elapsed = ((double)(end - start) /
                   CLOCKS_PER_SEC) * 1000.0;

        printFiles(files, count);
        printf("Время сортировки: %.3f мс\n", elapsed);
    }
    return 0;
}