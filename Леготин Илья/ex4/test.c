#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {

    char code[5];
    char *name;
    float price;
    float sale;
} Cassa;

typedef struct {
    char code[5];
    char *name;
    float price;
    int count;
} Cassa2;




int main() {

    // касса
    Cassa cassa_cs[5] = {{"0001", "Product A", 100, 10},
                          {"0002", "Product B", 200, 20},
                          {"0003", "Product C", 300, 30},
                          {"0004", "Product D", 400, 40},
                          {"0005", "Product E", 500, 50}
                         };

    Cassa2 *check_cassa = {};
                
    check_cassa = (Cassa2 *)malloc(5 * sizeof(Cassa2));
    check_cassa[0] = (Cassa2){"0001", "Product A", 100, 2};

    check_cassa[1] = (Cassa2){};
    strcpy(check_cassa[1].code, "0002");
    check_cassa[1].name = "Product B";
    check_cassa[1].price = 200;
    check_cassa[1].count = 3;

    printf("Count: %d\n", check_cassa[1].count);

    check_cassa[1].count ++;
    printf("Count: %d\n", check_cassa[1].count);



    printf("-----------------------\n");


    printf("Check: \n");
    printf("Total: %.2f\n", check_cassa[0].price * (check_cassa[0].count) + check_cassa[1].price * (check_cassa[1].count));

    // сканирование
    // char *code_inp = (char *)malloc(5 * sizeof(char));
    // printf("Enter product code: ");
    // scanf("%4s", code_inp);



    char code_inp[5] = "0003"; // Example input for testing

    if (sizeof(code_inp) != 5) {
        printf("Error: code_inp is too small.\n");
        return 1;
    }

    // размер массива
    size_t sz = sizeof(cassa_cs) / sizeof(Cassa);
    printf("Size of cassa: %zu\n", sz);


    int found = 0;


    // реализация поиска
    printf("----------------------\n");
    printf("Searching for product with code: %s\n", code_inp);
    for (int i = 0; i < sz; i++) {
        if (strcmp(code_inp, cassa_cs[i].code) == 0)
        {
            found = i;
            break;
        }
        else continue;
    }

    printf("Found product: %s\n", cassa_cs[found].name);
    // free(code_inp); 
    free (check_cassa);
    return 0;
}