#include <dirent.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_FILES 500
#define MAX_PATH_LEN 1024
#define MAX_NAME_LEN 260

typedef struct {
    char name[MAX_NAME_LEN];
    long size;
} FileInfo;

static void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int read_path_safe(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) {
        return -1;
    }
    char *nl = strchr(buf, '\n');
    if (nl) {
        *nl = '\0';
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
        return 1;
    }
    clear_line();
    return 0;
}

static int read_files(const char *path, FileInfo *files, int max_files) {
    DIR *dir = opendir(path);
    if (!dir) return -1;

    int count = 0;
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char full_path[MAX_PATH_LEN + MAX_NAME_LEN + 2];
        int needed = snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
        if (needed < 0 || (size_t)needed >= sizeof(full_path)) {
            printf("Пропуск: слишком длинный путь для %s\n", entry->d_name);
            continue;
        }

        struct stat st;
        if (stat(full_path, &st) != 0) {
            printf("Не удалось прочитать stat для %s, пропускаем\n", entry->d_name);
            continue;
        }

        if (!S_ISREG(st.st_mode)) {
            continue;
        }
        if (count >= max_files) {
            continue;
        }

        int n_name = snprintf(files[count].name, sizeof(files[count].name), "%s", entry->d_name);
        if (n_name < 0 || (size_t)n_name >= sizeof(files[count].name)) {
            printf("Пропуск: слишком длинное имя файла\n");
            continue;
        }
        files[count].size = (long)st.st_size;
        count++;
    }

    closedir(dir);
    return count;
}

static void sort_bubble(FileInfo *files, int n, int desc) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int swap = desc ? (files[j].size < files[j + 1].size)
                            : (files[j].size > files[j + 1].size);
            if (swap) {
                FileInfo tmp = files[j];
                files[j] = files[j + 1];
                files[j + 1] = tmp;
            }
        }
    }
}

static int cmp_asc(const void *a, const void *b) {
    const FileInfo *x = (const FileInfo *)a;
    const FileInfo *y = (const FileInfo *)b;
    if (x->size < y->size) return -1;
    if (x->size > y->size) return 1;
    return strcmp(x->name, y->name);
}

static int cmp_desc(const void *a, const void *b) {
    return -cmp_asc(a, b);
}

int main(void) {
    setlocale(LC_ALL, "");

    char path[MAX_PATH_LEN] = "";
    FileInfo files[MAX_FILES];
    int count = -1;
    int method = 1;
    int desc = 0;

    while (1) {
        printf("\n1 - каталог\n2 - метод (1: пузырёк, 2: qsort)\n3 - порядок (0: возр, 1: убыв)\n4 - показать\n0 - выход\n> ");
        int cmd;
        if (scanf("%d", &cmd) != 1) {
            clear_line();
            printf("Нужно число\n");
            continue;
        }
        clear_line();

        if (cmd == 0) break;

        if (cmd == 1) {
            printf("Путь: ");
            int ok = read_path_safe(path, sizeof(path));
            if (ok < 0) {
                printf("Ошибка ввода\n");
                continue;
            }
            if (ok == 0) {
                printf("Слишком длинный путь (макс. %d символов)\n", MAX_PATH_LEN - 1);
                continue;
            }
            count = read_files(path, files, MAX_FILES);
            if (count < 0) {
                printf("Не удалось открыть каталог\n");
            } else {
                printf("Файлов: %d\n", count);
            }
        } else if (cmd == 2) {
            printf("Метод (1/2): ");
            if (scanf("%d", &method) != 1 || (method != 1 && method != 2)) {
                clear_line();
                method = 1;
                printf("Неверно\n");
            } else {
                clear_line();
            }
        } else if (cmd == 3) {
            printf("Порядок (0/1): ");
            if (scanf("%d", &desc) != 1 || (desc != 0 && desc != 1)) {
                clear_line();
                desc = 0;
                printf("Неверно\n");
            } else {
                clear_line();
            }
        } else if (cmd == 4) {
            if (count <= 0) {
                printf("Сначала выбери каталог с файлами\n");
                continue;
            }
            clock_t t1 = clock();
            if (method == 1) {
                sort_bubble(files, count, desc);
            } else {
                qsort(files, (size_t)count, sizeof(FileInfo), desc ? cmp_desc : cmp_asc);
            }
            clock_t t2 = clock();
            double ms = (double)(t2 - t1) * 1000.0 / CLOCKS_PER_SEC;

            printf("Время: %.3f мс\n", ms);
            for (int i = 0; i < count; i++) {
                printf("%s — %ld байт\n", files[i].name, files[i].size);
            }
        } else {
            printf("Нет такого пункта\n");
        }
    }

    return 0;
}
