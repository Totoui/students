#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#include "hidden_file/common.h"

// объявим переменные для тейлоров
const int MAX_N = 1000, MAX_I = 18;

// размеры для дин памяти
const size_t sized = sizeof(double);
const size_t sizesh = sizeof(short);

// тейлоры
#include "hidden_file/elemf.h"




    FuncTeil tl_func[4] = {
        {"sin", sin, sin_tl},
        {"cos", cos, cos_tl},
        {"exp", exp, exp_tl},
        {"sh(x)", sinh, sinh_tl}
    };

// задания
#include "hidden_file/mod1.h"
#include "hidden_file/mod2.h"



int main(void)
{
    char *text =  
        "--------------------------------------------------------------\n"
        "Program of counting the taylor lines.\n"
        "You can choose:.\n"
        "1 - sin;\n"
        "2 - cos;\n"
        "3 - exp;\n"
        "4 - sinh\n"
        "'When you start choosing function, you input number (1, 2, 3,4)'\n"
        "--------------------------------------------------------------";

    puts(text);

    int choise;
    printf("You want to start[Y/N]: ");
    
    if ((choise = getchar()) == 'N' || (choise = getchar() == 'n')) return 0;

    

    while (1)
    {
        int *cg = malloc(sizeof(int));
        printf("You want module you want to use[1/2]:");
        scanf("%d", cg);

        switch (*cg)
        {
            case 1:
            {
                mod1(*cg);
                break;
            }
            case 2:
                mod2(*cg);
                break;
            default:
                printf("Error: module number must be 1 or 2.\n");
                break;
        }

        free(cg);
        cg = NULL;

        int *c = malloc(sizeof(int));

        printf("You want to continue[Y/N]: \n");

        while ((*c = getchar()) != '\n' && *c != EOF) {}

        if((*c = getchar()) == 'N' || (*c = getchar()) == 'n') return 0;
        free (c);
        c = NULL;
        
    }


    return 0;
}