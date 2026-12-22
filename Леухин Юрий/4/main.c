#include <stdio.h>
#include <stdbool.h>
#include <string.h>


typedef struct {
    char barcode[5];
    char name[30];
    int price;
    int discount;
} Product;


Product products[] = {
    {"1001", "Milk", 90, 10},
    {"1002", "Bread", 45, 5},
    {"1003", "Cheese", 320, 15},
    {"1004", "Apples", 120, 20},
    {"1005", "Tea", 180, 25}
};

int product_count = 5;


int find_product(char barcode[]) {
    for(int i = 0; i < product_count; i++) {
        int same = 1;

        for(int j = 0; j < 4; j++) {
            if(products[i].barcode[j] != barcode[j]) {
                same = 0;
                break;
            }
        }

        if(same == 1) return i;
    }

    return -1;
}


void show_products() {
    printf("\n=== PRODUCT CATALOG ===\n");

    for(int i = 0; i < product_count; i++) {
        printf("%s - %s, %d rub., discount %d%%\n",
               products[i].barcode, products[i].name,
               products[i].price, products[i].discount);
    }
}


void show_product(int index) {
    printf("\nBarcode: %s\n", products[index].barcode);
    printf("Name: %s\n", products[index].name);
    printf("Price: %d rub.\n", products[index].price);
    printf("Discount: %d%%\n", products[index].discount);
}


int scan_product() {
    char barcode[100];

    printf("\nEnter a four-digit barcode: ");

    if(scanf("%99s", barcode) != 1) return -1;

    if(strlen(barcode) != 4) {
        printf("invalid barcode\n");
        return -1;
    }

    for(int i = 0; i < 4; i++) {
        if(barcode[i] < '0' || barcode[i] > '9') {
            printf("invalid barcode\n");
            return -1;
        }
    }

    int index = find_product(barcode);

    if(index == -1) {
        printf("product not found\n");
        return -1;
    }

    show_product(index);
    return index;
}


int calculate_discount(int index, int quantity) {
    int cost = products[index].price * quantity;

    return (cost * products[index].discount + 50) / 100;
}


bool show_receipt(int quantities[]) {
    int total = 0, total_discount = 0;
    bool empty = true;

    printf("\n=== RECEIPT ===\n");
    printf("Name | Price | Quantity | Cost\n");

    for(int i = 0; i < product_count; i++) {
        if(quantities[i] > 0) {
            int cost = products[i].price * quantities[i];

            printf("%s | %d | %d | %d\n",
                   products[i].name, products[i].price,
                   quantities[i], cost);

            total += cost;
            total_discount += calculate_discount(i, quantities[i]);
            empty = false;
        }
    }

    if(empty) {
        printf("The receipt is empty.\n");
        return false;
    }

    printf("\nTotal cost: %d rub.\n", total);
    printf("Total discount: %d rub.\n", total_discount);
    printf("Amount to pay: %d rub.\n", total - total_discount);

    return true;
}


int main() {
    int quantities[5] = {0};
    int command, scanned = -1;

    while(true) {
        printf("\n=== ELECTRONIC CASH REGISTER ===\n");
        printf("1 - product catalog\n");
        printf("2 - scan product\n");
        printf("3 - show scanned product\n");
        printf("4 - add scanned product to receipt\n");
        printf("5 - show receipt\n");
        printf("6 - finish purchase\n");
        printf("0 - exit\n");
        printf("Your choice: ");

        if(scanf("%d", &command) != 1) {
            int ch = getchar();
            while(ch != '\n' && ch != EOF) ch = getchar();
            if(ch == EOF) return 0;
            printf("invalid input\n");
            continue;
        }

        switch(command) {
        case 1:
            show_products();
            break;

        case 2:
            scanned = scan_product();
            break;

        case 3:
            if(scanned == -1) printf("No product scanned.\n");
            else show_product(scanned);
            break;

        case 4:
            if(scanned == -1) {
                printf("Scan a product first.\n");
            } else {
                quantities[scanned]++;
                printf("Product added to receipt.\n");
                scanned = -1;
            }
            break;

        case 5:
            show_receipt(quantities);
            break;

        case 6:
            if(show_receipt(quantities)) {
                printf("\nPurchase completed.\n");
                for(int i = 0; i < product_count; i++) quantities[i] = 0;
                scanned = -1;
            }
            break;

        case 0:
            printf("\nGoodbye!\n");
            return 0;

        default:
            printf("invalid input\n");
        }
    }
}
