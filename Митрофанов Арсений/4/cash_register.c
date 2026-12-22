#include <stdio.h>

typedef struct {
    char barcode[4];
    const char *name;
    int price;
    int discount;
} Product;

const Product products[] = {
    {{'1', '2', '3', '4'}, "Bread", 79, 5},
    {{'0', '0', '2', '1'}, "Milk", 97, 14},
    {{'3', '4', '5', '6'}, "Apple", 42, 7}
};

enum { PRODUCT_COUNT = sizeof products / sizeof products[0] };

int read_input(char input[4])
{
    int ch;
    int length = 0;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (length < 4)
            input[length] = (char)ch;
        if (length < 5)
            length++;
    }

    if (ch == EOF && length == 0)
        return -1;
    return length;
}

int find_product(const char barcode[4])
{
    for (int i = 0; i < PRODUCT_COUNT; i++) {
        int j = 0;
        while (j < 4 && barcode[j] == products[i].barcode[j])
            j++;
        if (j == 4)
            return i;
    }
    return -1;
}

void print_purchase(const int quantities[], int show_receipt)
{
    long long total = 0;
    long long discount = 0;

    for (int i = 0; i < PRODUCT_COUNT; i++) {
        if (quantities[i] == 0)
            continue;

        long long cost = (long long)products[i].price * quantities[i];
        if (show_receipt) {
            if (total == 0)
                puts("\nProduct | Price per one | Quantity | Cost");
            printf("%s | %d rub. | %d | %lld rub.\n",
                   products[i].name, products[i].price, quantities[i], cost);
        }

        total += cost;
        discount += cost * products[i].discount;
    }

    if (total == 0) {
        puts("Receipt is empty. Please add items first.");
        return;
    }

    long long discount_rounded = (discount + 50) / 100;
    if (show_receipt) {
        printf("Total cost: %lld rub.\n", total);
        printf("Total discount: %lld rub.\n", discount_rounded);
    }
    printf("To pay: %lld rub.\n", total - discount_rounded);
}

int main(void)
{
    int quantities[PRODUCT_COUNT] = {0};
    int scanned = -1;
    char input[4];

    puts("Electronic cash register");
    puts("Catalog:");
    for (int i = 0; i < PRODUCT_COUNT; i++)
        printf("%.4s - %s\n", products[i].barcode, products[i].name);

    for (;;) {
        puts("\n1. Scan product"
             "\n2. Show product description"
             "\n3. Add product to receipt"
             "\n4. Print receipt"
             "\n5. Calculate total amount to pay"
             "\n0. Exit");
        printf("Choose option: ");
        fflush(stdout);

        int length = read_input(input);
        if (length == -1)
            return 0;
        if (length != 1) {
            puts("Choose option from 0 to 5.");
            continue;
        }

        switch (input[0]) {
        case '1':
            printf("Enter barcode (4 digits): ");
            fflush(stdout);
            length = read_input(input);
            if (length == -1)
                return 0;
            scanned = length == 4 ? find_product(input) : -1;
            if (scanned == -1)
                puts("Product with such barcode not found.");
            else
                puts("Product scanned.");
            break;
        case '2':
            if (scanned == -1) {
                puts("Please scan a product first.");
            } else {
                const Product *product = &products[scanned];
                printf("%.4s - %s, price %d rub., discount %d%%\n",
                       product->barcode, product->name, product->price,
                       product->discount);
            }
            break;
        case '3':
            if (scanned == -1) {
                puts("Please scan a product first.");
            } else {
                quantities[scanned]++;
                scanned = -1;
                puts("Product added to receipt.");
            }
            break;
        case '4':
            print_purchase(quantities, 1);
            break;
        case '5':
            print_purchase(quantities, 0);
            break;
        case '0':
            return 0;
        default:
            puts("Choose option from 0 to 5.");
        }
    }
}