#ifndef TAYLORE_COMMON_H
#define TAYLORE_COMMON_H

#include <stddef.h>

extern const int MAX_N;
extern const int MAX_I;
extern const size_t sized;
extern const size_t sizesh;

typedef struct {
    char *namef;
    double (*elfunc)(double);
    double (*teilorfunc)(double *, short *, double *);
} FuncTeil;

extern FuncTeil tl_func[4];

#endif
