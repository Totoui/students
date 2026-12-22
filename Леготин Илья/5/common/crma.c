#include "hidden_file/gusfile.h"

G_US_FILE *cremass(G_US_FILE *massive, const char *path, long long size, size_t n)
{
    char *name = malloc(strlen(path) + 1);
    if (name == NULL) {
        perror("malloc");
        return NULL;
    }
    strcpy(name, path);

    G_US_FILE *tmp = realloc(massive, (n + 1) * sizeof *massive);
    if (tmp == NULL) {
        perror("realloc");
        free(name);
        return NULL;
    }

    tmp[n].df_name = name;
    tmp[n].df_size = size;
    return tmp;
}