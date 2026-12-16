#include "../hidden_file/common.h"
#include "../hidden_file/mod2.h"

#include <stdio.h>
#include <stdlib.h>

void mod2(char)
{

    char *accur = NULL, c;
    short lens = 0;


    accur = (char*)malloc(sizeof(char));
    if (accur == NULL) {
        return;
    }

    double *arg = malloc(sized), *acc = malloc(sized);
    short *anw = malloc(sizesh), *nmax = malloc(sizesh);


    double *res = malloc(sized), *tl_res = malloc(sized);

    printf("Input NMax: ");
    scanf("%hd", nmax);

    printf("Input number of function: ");
    scanf("%hd", anw);

    if(*anw != 1 && *anw != 2 && *anw != 3 && *anw != 4)
    {
        printf("Inccorect");
        free(arg);
        free(acc);
        free(anw);
        free(nmax);
        free(res);
        free(tl_res);
        free(accur);
        return ;
    }

        

    printf("Input argument x = ");
    scanf("%lf", arg);


    int *g = malloc(sizeof(int));
    while ((*g = getchar()) != '\n' && *g != EOF) {}
    free (g);

    printf("Accurce: ");
    while ((c = getchar()) != '\n' && c != EOF) {
        accur[lens] = (char)c;
        lens++;
        char *new_accur = (char*)realloc(accur, lens + 1);
        if (new_accur == NULL) {
            free(accur);
            return;
        }
        accur = new_accur;
    }
    accur[lens] = '\0';

    *acc = atof(accur);


    printf("Number |%s(%.3f)|%s_tl(%.3f)|  res-tl_res|\n", tl_func[*anw-1].namef, *arg, tl_func[*anw-1].namef, *arg);
    printf("------------------------------------------------\n");
    for (short i = 0; i < *nmax; i++)
    {
        *res = tl_func[*anw-1].elfunc(*arg);
        *tl_res = tl_func[*anw-1].teilorfunc(arg, &i, acc);
        printf("%+6d | %+.8f | %+.8f| %+.8f \n", i + 1, *res, *tl_res, *res - *tl_res);
    }

    free(arg);
    free(acc);
    free(anw);
    free(nmax);
    free(res);
    free(tl_res);
    free(accur);
}