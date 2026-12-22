#include "hidden_file/gusfile.h"

static void swap_file(G_US_FILE *left, G_US_FILE *right)
{
    G_US_FILE tmp = *left;
    *left = *right;
    *right = tmp;
}

int hoare(G_US_FILE *arr, int low, int high)
{
    long long pivot = arr[low + (high - low) / 2].df_size;
    int i = low - 1;
    int j = high + 1;

    while (1) {
        do {
            i++;
        } while (arr[i].df_size < pivot);

        do {
            j--;
        } while (arr[j].df_size > pivot);

        if (i >= j) {
            return j;
        }

        swap_file(&arr[i], &arr[j]);
    }
}

G_US_FILE *gusort(G_US_FILE *massive, int low, int high)
{
    if (low >= high) {
        return massive;
    }

    int p = hoare(massive, low, high);
    gusort(massive, low, p);
    gusort(massive, p + 1, high);
    return massive;
}