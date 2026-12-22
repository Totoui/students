#include "hidden_file/imanum.h"
#include <stdlib.h>

char* image_num(int n)
{
    if (n < 2 || n > 5) return NULL;

    char* right_answ = malloc(n * sizeof(char));
    if(!right_answ) return NULL;

    char arr[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int size = 9;

    int idx = rand() % size + 1;
    right_answ[0] = arr[idx];

    for (int j = idx; j < size - 1; j++) 
        {
            arr[j] = arr[j + 1];
        }
    size--; // учитываем только первые size элементов
    
    
    for(int i = 1; i < n; i++)
    {
        int idx = rand() % size;
        right_answ[i] = arr[idx];

        
        for (int j = idx; j < size - 1; j++) 
        {
            arr[j] = arr[j + 1];
        }
        size--; // учитываем только первые size элементов
    }

    return right_answ;
}