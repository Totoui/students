#include "hidden_file/gusfile.h"


ptrdiff_t mgetline(char **path, size_t *n, FILE *stream)
{
    if (!path || !n || !stream) return -1;

    if (*path == NULL || *n == 0) {
        *n = 128;
        *path = malloc(*n);
    }
        if (!*path) return -1;

    size_t pos = 0;
    int c;

    while ((c = fgetc(stream)) != EOF) {
        // Оставляем место под текущий символ и завершающий '\0'
        if (pos + 1 >= *n) {
            size_t new_cap = *n * 2;
            char *new_ptr = realloc(*path, new_cap);
            if (!new_ptr) return -1;
            *path = new_ptr;
            *n = new_cap;
        }

        (*path)[pos++] = (char)c;
        if (c == '\n') break;
    }

    if (pos == 0 && c == EOF) return -1;

    (*path)[pos] = '\0';
    return (ptrdiff_t)pos;

}