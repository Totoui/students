#include <stdio.h>
#include <string.h>


struct Product {
    char bar[5];
    char name[50];
    double price;
    int discount;
    int counts;
};


int main() {
    struct Product store[] = {
        {"0001", "Milk", 80.0, 10, 0},
        {"0002", "Bread", 45.0, 1, 0},
        {"0003", "Cheese", 350.0, 15, 0},
        {"0004", "Eggs", 100, 5, 0},
        {"0005", "Chicken", 400, 7, 0},
        {"0006", "Cottage cheese", 80, 50, 0}
    };
    int store_size = 6;

    char ans;

    char choice[5];
    
    int found; // флаг, нашли ли мы товар

    do {
        printf("Vvedite barcodes :\n");
        if (scanf("%4s", choice) != 1) {
            printf("Oshibka vvoda\n");
            break;
        }
        while (getchar() != '\n'); // чистим буфер, если ввели больше 4 символов

        // 1. Ищем товар в массиве
        found = 0;
        for (int i = 0; i < store_size; i++) {
            if (strcmp(choice, store[i].bar) == 0) {
                store[i].counts++;
                printf("%s - Name, %.2f - Price, %d - Discount\n",
                    store[i].name, store[i].price, store[i].discount);
                found = 1;
                break; 
            }
        }


        if (!found) {
            printf("Tovar s takim barcode ne nayden!\n");
        }

        
        int valid;
        do {
            valid = 1;
            printf("Vi bi hoteli kupit chto to eshe (y/n)?\n");
            if (scanf(" %c", &ans) != 1 || (ans != 'y' && ans != 'n')) {
                printf("Neverniy simvol\n");
                valid = 0; 
            }
            while (getchar() != '\n'); 
        } while (!valid);

    } while (ans != 'n');



    double sum = 0.0;
    double ressum = 0.0;
    double sum_discount = 0.0;

    for (int i = 0; i < store_size; i++) {
        if (store[i].counts > 0) {
            sum += store[i].counts * store[i].price;
            ressum += store[i].counts * (store[i].price - store[i].price * store[i].discount / 100);
            sum_discount += store[i].counts * (store[i].price * store[i].discount / 100.0);
        }
    }


    if (sum == 0) {
        printf("Check pust, pocupok ne soversheno");
        return 0;
    }

    printf("Name | Price | Counts | Total\n");
    
    for (int i = 0; i < store_size; i++) {
        if (store[i].counts > 0) {
            
            printf("%s | %.2f |  %d | %.2f \n",
                store[i].name,
                store[i].price,
                store[i].counts,
                store[i].counts*store[i].price);
        }
    }
    printf("TotalSum: %.2f | TotalDiscount: %.2f | TotalPrice: %.2f \n", sum , sum_discount, ressum);

    return 0;
}