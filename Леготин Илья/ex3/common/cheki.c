#include "../hidden_file/cheki.h"
void cheki(char *anw, char* righ, int n)
{
    int bull = 0, cow = 0;
    for(int i = 0; i < n; i++)
    {
        // printf("----anw[%d]: %c\trigh[%d]: %c\tbulls: %d\n", i, anw[i], i, righ[i], bull);
        if(anw[i]==righ[i])
        {
            bull += 1;
        }
            
        else
        {
            for(int j = 0; j < n; j++)
            {
                // printf("anw[%d]: %c\trigh[%d]: %c\tcows: %d\n", j, anw[j],  i, righ[i], cow);
                if(anw[j]==righ[i])
                {
                    cow += 1;
                
                }
                else continue;
            }
        }
    }
    
    printf("Cows:%d\tBulls:%d\n", cow, bull);
}