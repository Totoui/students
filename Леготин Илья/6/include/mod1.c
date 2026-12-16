#include "../hidden_file/common.h"
#include "../hidden_file/mod1.h"

#include <stdio.h>
#include <stdlib.h>

void mod1(char)
{
    char *accur = NULL, c;
    short lens = 0;


    accur = (char*)malloc(sizeof(char));
    if (accur == NULL) {
        return;
    }

    double *arg = malloc(sized);
    double *acc = malloc(sized);
    short *n = malloc(sizesh);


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




    printf("Input argument x = ");
    scanf("%lf", arg);



    printf("Number of terms n = ");
    scanf("%hd", n);

    short *anw = malloc(sizeof(short));

    printf("Input number of function: ");
    scanf("%hd", anw);

    if(*anw != 1 && *anw != 2 && *anw != 3 && *anw != 4)
    {
        printf("Inccorect");
        free(accur);
        free(arg);
        free(n);
        free(acc);
        free(anw);
        return ;
    }

    
    double b;
    short h;



    if (*acc == 0)
    {
        b = *acc;
    }
    else
        b = *acc;


    if (b > 1)
        h = lens - 2;
    else
        h = lens - 4;

    

    printf("----------\n");

    double tl_res = tl_func[*anw-1].teilorfunc(arg, n, acc);
    double res = tl_func[*anw-1].elfunc(*arg);

    printf("%s(%f) = %.*f\n", tl_func[*anw-1].namef, *arg, h, res);
    printf("%s_tl(%f) = %.*f\n", tl_func[*anw-1].namef, *arg, h, tl_res);
    printf("%s(%f) - %s_tl(%f) = %.*f\n", tl_func[*anw-1].namef, *arg, tl_func[*anw-1].namef, *arg, h, res - tl_res);
    printf("Number of terms in the Taylor series: %hd\n", *n);

    free(accur);
    free(arg);
    free(n);
    free(acc);
    free(anw);
}