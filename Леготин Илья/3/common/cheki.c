#include "hidden_file/cheki.h"
#include <stdio.h>
void cheki(char *anw, char* righ, int n)
{
    int bull = 0, cow = 0;
    for(int i = 0; i < n; i++)
    {
        if(anw[i]==righ[i])
        {
            bull++;
        }
            
        else
        {
            for(int j = 0; j < n; j++)
            {
                if(anw[j]==righ[i])
                {
                    cow++;
                    break;
                
                }
            }
        }
    }
    printf("Cows:%d\tBulls:%d\n", cow, bull);
}