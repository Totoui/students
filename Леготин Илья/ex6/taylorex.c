#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// подключим факториал
#include "../ex6/common/fctr.c"

// объявим переменные для тейлоров
const int MAX_N = 1000, MAX_I = 18;

// размеры для дин памяти
const int sized = sizeof(double);
const int sizesh = sizeof(short);

// тейлоры
#include "../ex6/common/elemf.c"


// структура функций
typedef struct{
    char* namef;
    double (*elfunc)(double);
    double (*teilorfunc)(double*, short*, double*);

}FuncTeil;

    FuncTeil tl_func[4] = {
        {"sin", sin, sin_tl},
        {"cos", cos, cos_tl},
        {"exp", exp, exp_tl},
        {"sh(x)", sinh, sinh_tl}
    };

// задания
#include "../ex6/common/mod1.c"
#include "../ex6/common/mod2.c"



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

    char *choise = malloc(sizeof(char));
    printf("You want to start[Y/N]: ");
    scanf("%c", choise);
    if (*choise == 'N' || *choise == 'n')
    {
        free(choise);
        void *choise = NULL;
        return 0;
    }



    while (1)
    {
        char *cg = malloc(sizeof(char));
        printf("You want module you want to use[1/2]:");
        scanf(" %c", cg);

        switch (*cg)
        {
            case '1':
            {
                mod1(*cg);
                break;
            }
            case '2':
                mod2(*cg);
                break;
            default:
                printf("Error: module number must be 1 or 2.\n");
                break;
        }

        printf("You want to continue[Y/N]: ");
        scanf("%c[^\n]", choise);
        if (*choise == 'n' || *choise == 'N')
        {
            free(choise);
            free(cg);

            void *choise = NULL, *cg = NULL;
            return 0;
        }
    }

    return 0;
}