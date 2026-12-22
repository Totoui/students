#include <stdio.h>
#include <string.h>

typedef struct {
    char barcode[5];
    char name[20];
    int price;
    int discount;
    int quantity;
} Product;

int main(void) {
    Product products[] = {
        {"1001", "Bread", 50, 10, 0},
        {"1002", "Milk", 80, 5, 0},
        {"1003", "Apples", 120, 15, 0},
        {"1004", "Coffee", 250, 20, 0},
        {"1005", "Chocolate", 100, 50, 0}
    };
    int product_count = sizeof(products) / sizeof(products[0]);
    int scanned = -1;
    int choice;

    printf("Product catalog:\n");
    for (int i = 0; i < product_count; i++) {
        printf("%s - %s - %d rubles - discount %d%%\n",
               products[i].barcode, products[i].name,
               products[i].price, products[i].discount);
    }

    while (1) {
        printf("\n1. Scan a product\n");
        printf("2. Show scanned product\n");
        printf("3. Add scanned product to receipt\n");
        printf("4. Print receipt\n");
        printf("5. Calculate total\n");
        printf("0. Exit\n");
        printf("Choose an operation: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            char barcode[10];

            printf("Enter the 4-digit barcode: ");
            if (scanf("%9s", barcode) != 1) {
                return 1;
            }

            scanned = -1;
            for (int i = 0; i < product_count; i++) {
                if (strcmp(barcode, products[i].barcode) == 0) {
                    scanned = i;
                    break;
                }
            }

            if (scanned == -1) {
                printf("Product not found.\n");
            } else {
                printf("Product scanned.\n");
            }
        } else if (choice == 2) {
            if (scanned == -1) {
                printf("Scan a product first.\n");
            } else {
                Product product = products[scanned];
                printf("%s - %s - %d rubles - discount %d%%\n",
                       product.barcode, product.name,
                       product.price, product.discount);
            }
        } else if (choice == 3) {
            if (scanned == -1) {
                printf("Scan a product first.\n");
            } else {
                products[scanned].quantity++;
                printf("Product added to receipt.\n");
            }
        } else if (choice == 4 || choice == 5) {
            int total = 0;
            int discount = 0;
            int has_products = 0;

            if (choice == 4) {
                printf("\nReceipt\n");
            }

            for (int i = 0; i < product_count; i++) {
                if (products[i].quantity > 0) {
                    int item_total = products[i].price * products[i].quantity;
                    has_products = 1;
                    total += item_total;
                    discount += item_total * products[i].discount / 100;

                    if (choice == 4) {
                        printf("%s - %d rubles - quantity %d - %d rubles\n",
                               products[i].name, products[i].price,
                               products[i].quantity, item_total);
                    }
                }
            }

            if (!has_products) {
                printf("The receipt is empty.\n");
            } else {
                printf("Total: %d rubles\n", total);
                printf("Discount: %d rubles\n", discount);
                printf("To pay: %d rubles\n", total - discount);
            }
        } else {
            printf("Choose an operation from 0 to 5.\n");
        }
    }

    return 0;
}
