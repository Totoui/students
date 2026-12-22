#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// получение случайного числа от 2 до 5
#include "hidden_file/imanum.h"

// проверка чисел и вывод кол-ва
#include "hidden_file/cheki.h"

#include <hidden_file/valgu.h>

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
        scanf(" %d", &r);
    }


    

    // строка с правиьным ответом
    char *righ = image_num(r);
    if (!righ) return 1;
    char answ[6];
    memcpy(answ, righ, (size_t)r);
    answ[r] = '\0';
    free(righ);


    // хиты
    int ht = 0;
    
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // просто пропускаем символы
    }
    while (1)
    {
        char rig[128];

        printf("Input your answer:");
        if (fgets(rig, sizeof(rig), stdin) == NULL)
            return 1;

        size_t l = strcspn(rig, "\r\n");
        int has_newline = rig[l] != '\0';
        rig[l] = '\0';

        if (!has_newline && !feof(stdin))
        {
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Error: input is too long.\n");
            continue;
        }

        if(!valid_guess(rig, r))
        {
            printf("It have to different numbers.\n");
            continue;
        }

        if(strcmp(rig, answ) == 0)
        {
            ht += 1 ;
            printf("You won! Your scor: %d.\n", ht);
            break;
        }
        else
        {
            ht += 1;
            cheki(rig, answ, r);
            continue;
        }
    }

    return 0;
}