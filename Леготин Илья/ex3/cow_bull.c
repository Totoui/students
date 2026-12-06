#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// получение случайного числа от 2 до 5
#include "../ex3/common/imanum.c"

// проверка чисел и вывод кол-ва
#include "../ex3/common/cheki.c"



int main() 
{
    // больше случайности
    int nh = time(NULL) % 100 + 1;
    srand(nh*time(NULL));


    // переменая кол-ва символов
    int r;

    printf("Inpur n: ");
    scanf("%d", &r);

    while (r < 2 || r > 5)
    {
        printf("Error: n must be between 2 and 5.\n");
        printf("Input n: ");
        scanf("%d", &r);
    }


    

    // строка с правиьным ответом
    char *righ = image_num(r), answ[r];
    if (!righ) return 1;
    for(int i = 0; i<r; i++)
    {
        answ[i] = righ[i];
        // printf("%d\n", answ[i]);
    }
    free(righ);


    // хиты
    int ht = 0;
    while (1)
    {
        char *rig = malloc(r * sizeof(char));

        printf("Input your answer: ");
            for (int i = 0; i < r+1; i++) 
            {
                while (rig[i] != EOF); // Очистка буфера ввода
                rig[i] = getchar();
            }

        
        if(memcmp(rig, answ, r*sizeof(char)) == 0)
        {
            free(rig);
            printf("You won! Your scor: %hd.\n", ht);

            break;
        }
        else
        {
            ht += 1;
            cheki(rig, answ, r);
            free(rig);
            continue;
        }
    }

    return 0;
}