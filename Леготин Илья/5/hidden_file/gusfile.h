#ifndef EX_5
#define EX_5

#include <dirent.h>
#include <sys/stat.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char *df_name;
    long long df_size;
} G_US_FILE;

#endif

#ifndef MYGETL
#define MYGETL
ptrdiff_t mgetline(char **lineptr, size_t *n, FILE *stream);
#endif

#ifndef G_USER_FILES
#define G_USER_FILES
G_US_FILE *cremass(G_US_FILE *massive, const char *path, long long size, size_t n);
#endif

#ifndef QUICKSORT
#define QUICKSORT
int hoare(G_US_FILE *arr, int low, int high);
G_US_FILE *gusort(G_US_FILE *massive, int low, int high);
#endif

#ifndef BUBBLESORT
#define BUBBLESORT
G_US_FILE *bsort(G_US_FILE *massive, int n);
#endif