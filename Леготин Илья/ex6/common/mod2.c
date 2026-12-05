#include "../include/module2.h"

void mod2(char)
{

    double *arg = malloc(sized), *acc = malloc(sized);
    short *n = malloc(sizesh), *anw = malloc(sizesh), *nmax = malloc(sizesh);

    double *res = malloc(sized), *tl_res = malloc(sized);

    printf("Input NMax: ");
    scanf("%hd", nmax);

    printf("Input number of function: ");
    scanf("%hd", anw);

    printf("Input argument x = ");
    scanf("%lf", arg);


    printf("Number |%s(%.3f)|%s_tl(%.3f)|  res-tl_res|\n", tl_func[*anw-1].namef, *arg, tl_func[*anw-1].namef, *arg);
    printf("------------------------------------------------\n");
    for (short i = 0; i < *nmax; i++)
    {
        *res = tl_func[*anw-1].elfunc(*arg);
        *tl_res = tl_func[*anw-1].teilorfunc(arg, &i, acc);
        printf("%+6d | %+.8f | %+.8f| %+.8f \n", i + 1, *res, *tl_res, *res - *tl_res);
    }

    free(arg);
    free(n);
    free(acc);
    free(anw);
    free(nmax);
    free(res);
    free(tl_res);
}