#include "hidden_file/gusfile.h"

G_US_FILE *bsort(G_US_FILE *massive, int n)
{
    for(int i = 0; i < n-1; i++)
    {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++)
        {
            if(massive[j].df_size > massive[j+1].df_size)
            {
                G_US_FILE temp = massive[j];
                massive[j] = massive[j+1];
                massive[j+1] = temp;
                swapped = 1;
            }
        }

        if(!swapped) break;
    }
    return massive;
}