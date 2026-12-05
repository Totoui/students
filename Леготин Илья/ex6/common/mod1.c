#include "../include/module1.h"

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



    printf("Accurce: ");
    while ((c = getchar()) != '\n' && c != EOF) {
        accur[lens] = (char)c;
        lens++;
        char *new_accur = (char*)realloc(accur, (size_t)lens + 1U);
        if (new_accur == NULL) {
            free(accur);
            return;
        }
        accur = new_accur;
    }
    accur[lens] = '\0';




    printf("Input argument x = ");
    scanf("%lf", arg);



    printf("Number of tems n = ");
    scanf("%hd", n);

    char *anw = malloc(sizeof(char));

    printf("What function: ");
    scanf("%hd", anw);

    
    double b;
    short h;



    if (atof(accur) == 0)
    {
        b = atof(accur);
    }
    else
        b = atof(accur);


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
    printf("Number of terms in the Taylor series: %d\n", n);

    free(accur);
    free(arg);
    free(n);
    free(acc);
}