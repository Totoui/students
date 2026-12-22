#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>
#include <string.h>

void bubble_sort(long long arr[], char key[][260], int size, int is_descending)
{
    char temp_key[260];
    for (int i = 0; i < size - 1; ++i)
    {
        for (int j = 0; j < size - 1 - i; ++j)
        {
            if (is_descending ? arr[j] < arr[j+1] : arr[j] > arr[j+1])
            {
                long long temp_arr = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp_arr;

                strcpy(temp_key, key[j]);
                strcpy(key[j], key[j + 1]);
                strcpy(key[j + 1], temp_key);
            }
        }
    }
}

void selection_sort(long long arr[], char key[][260], int size, int is_descending)
{
    char temp_key[260];
    for(int i = 0; i < size - 1; ++i)
    {
        int target_index = i;
        for(int j = i + 1; j < size; ++j)
            if (is_descending ? arr[target_index] < arr[j] : arr[target_index] > arr[j])
                target_index = j;

        if (target_index != i)
        {
            long long temp_arr = arr[i];
            arr[i] = arr[target_index];
            arr[target_index] = temp_arr;

            strcpy(temp_key, key[i]);
            strcpy(key[i], key[target_index]);
            strcpy(key[target_index], temp_key);
        }
    }
}

int main()
{
    printf("\nFILE MANAGER\n\n");

    char path[1024];
    printf("Enter the path to the directory: ");

    char c;
    int i = 0;
    while ((c = getchar()) != '\n')
    {
        path[i++] = c;
    }
    path[i] = '\0';   

    DIR* dir = opendir(path);
    if (!dir)
    {
        printf("Error\n");
        return 1;
    }

    int file_count = 0;
    struct dirent *entry;
    struct stat st;
    char file_path[1500];

    int max_file_count = 500;
    char files_name[max_file_count][260];
    long long files_size[max_file_count];

    while (entry = readdir(dir))
    {
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        if (file_count >= max_file_count)
        {
            printf("Reached maximum limit of %d files.\n", max_file_count);
            break;
        }

        snprintf(file_path, sizeof(file_path), "%s/%s", path, entry->d_name);
            
        if(stat(file_path, &st) == 0 && S_ISREG(st.st_mode))
        {
            files_size[file_count] = (long long)st.st_size;
            snprintf(files_name[file_count], sizeof(files_name[file_count]), "%s", entry->d_name);
            ++file_count;
        }
    }
    closedir(dir);

    if (!file_count)
    {
        printf("There are no files\n");
        return 0;
    }

    do
    {
        int sort_algorithm = -1;
        printf("\nChoose preferred sort algorithm: \n");
        printf("0. Bubble sort(in descending order)\n");
        printf("1. Bubble sort(in ascending order)\n");
        printf("2. Selection sort(in descending order)\n");
        printf("3. Selection sort(in ascending order)\n");
        printf("\n");

        do 
        {
            printf("Your choice: ");
            scanf("%d", &sort_algorithm);
        } while(sort_algorithm < 0 || sort_algorithm > 3);

        clock_t start_time = clock();
        if (sort_algorithm == 0)
            bubble_sort(files_size, files_name, file_count, 1);
        else if(sort_algorithm == 1)
            bubble_sort(files_size, files_name, file_count, 0);
        else if (sort_algorithm == 2)
            selection_sort(files_size, files_name, file_count, 1);
        else if(sort_algorithm == 3)
            selection_sort(files_size, files_name, file_count, 0);
        clock_t end_time = clock();

        double sort_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

        printf("\nSorted catalogue:\n");
        for (int i = 0; i < file_count; ++i)
            printf("%s - %lld bytes\n", files_name[i], files_size[i]);

        printf("\nSorting time: %.5f seconds\n", sort_time);

        char response = '\0';
        printf("\nDo you want to resort with another sort algorithm? (n\\y)\n");
        
        while (response != 'n' && response != 'y')
            scanf(" %c", &response);

        if (response == 'n')
            break;
        
    } while (1);

    return 0;
}