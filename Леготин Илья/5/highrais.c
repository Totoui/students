#include "hidden_file/gusfile.h"
#include <time.h>

// struct of future user's file and its size



int main(void) {

    char *line = NULL;
    size_t cap = 0;
    ptrdiff_t len;
    struct stat st;
    G_US_FILE *mass_file = NULL; 
    size_t num_fil = 0;



    printf("Input path:\n");

    // get user path

    while ((len = mgetline(&line, &cap, stdin)) != -1) {

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0' || strcmp(line, "exit") == 0) {
            break;
        }

        // Path

        printf("Path:%s\n------------\n", line);

        for (size_t i = 0; i < num_fil; i++) {
            free(mass_file[i].df_name);
        }
        free(mass_file);
        mass_file = NULL;
        num_fil = 0;

        // star working woth path
        DIR *dir = opendir(line);
        if (dir == NULL) {
            perror("DIR can't be openned");
            free(line);
            return 1;
        }

        // print files

        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL) 
        {

            size_t d_name_len = strlen(entry->d_name);
            if ((strcmp(entry->d_name, ".") == 0) || (strcmp(entry->d_name, "..") == 0) ||
                entry->d_name[0] == '~' ||
                (d_name_len >= 4 && strcmp(entry->d_name + d_name_len - 4, ".tmp") == 0)) continue;
            else
            {
                char local_path[384];
                snprintf(local_path, sizeof(local_path), "%s\\%s", line, entry->d_name);
                

                if (stat(local_path, &st) == 0)
                {
                    if (!S_ISREG(st.st_mode)) {
                        continue;
                    }

                    long long local_size = (long long)st.st_size / 1024 + (st.st_size % 1024 != 0);
                    
                    // creating massive of value
                    G_US_FILE *tmp = cremass(mass_file, entry->d_name, local_size, num_fil);
                    if (tmp == NULL) {
                        perror("cremass");
                        return 1;
                    }
                    mass_file = tmp;


                        printf("%s: size - %lld kB\n", 
                            mass_file[num_fil].df_name, 
                            mass_file[num_fil].df_size);

                    num_fil++;
                }
                else
                {
                    perror("Not find such file");
                    return 1;
                }
            }
        }   

        closedir(dir);
        free(line);
        line = NULL;

        char t;
        printf("Sort files? (y/n): ");
        if (mgetline(&line, &cap, stdin) == -1) {
            break;
        }
        line[strcspn(line, "\r\n")] = '\0';
        t = line[0];

        if (t != 'N' && t != 'n') {
            if (num_fil > 0) {
                int sortMethod;
                printf("Choose sorting method: bubble (1), Hoare quicksort (2): ");
                if (mgetline(&line, &cap, stdin) == -1) {
                    break;
                }
                sortMethod = (line[0] == '1') ? 1 : (line[0] == '2') ? 2 : 0;

                clock_t start = clock();
                if (sortMethod == 1) {
                    mass_file = bsort(mass_file, (int)num_fil);
                } else if (sortMethod == 2) {
                    mass_file = gusort(mass_file, 0, (int)num_fil - 1);
                } else {
                    fprintf(stderr, "Unknown sorting method\n");
                    continue;
                }
                clock_t end = clock();

                printf("Sorting time: %.6f sec\n",
                    (double)(end - start) / CLOCKS_PER_SEC);

                int c;
                printf("Sort from lowest (1) or highest (2): ");
                if (mgetline(&line, &cap, stdin) == -1) {
                    break;
                }
                c = (line[0] == '1') ? 1 : (line[0] == '2') ? 2 : 0;

                switch (c) {
                    case 1:
                        for (size_t i = 0; i < num_fil; i++) {
                            printf("%s - %lld kB\n",
                                mass_file[i].df_name,
                                mass_file[i].df_size);
                        }
                        break;
                    case 2:
                        for (size_t i = num_fil; i > 0; i--) {
                            printf("%s - %lld kB\n",
                                mass_file[i - 1].df_name,
                                mass_file[i - 1].df_size);
                        }
                        break;
                    default:
                        fprintf(stderr, "Unknown sorting option\n");
                        break;
                }
            }
        }

        printf("-------------\nInput next path:\n");

    }

    for (size_t i = 0; i < num_fil; i++) {
        free(mass_file[i].df_name);
    }
    free(mass_file);
    free(line);
    return 0;
}
