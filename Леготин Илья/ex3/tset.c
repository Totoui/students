#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));
    int n = 3;

    int arr[] = {0,1,2,3,4,5,6,7,8,9};
    int size = 10;

    for (int i = 0; i < n; i++) {
        int idx = rand() % size;

    printf("%d \n", arr[idx]);

    for (int j = idx; j < size - 1; j++) {
        arr[j] = arr[j + 1];
    }

    
    size--;
    }

    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]); // 10 20 40 50
    }
    return 0;
}