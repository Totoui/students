#include <stdio.h>
#include <string.h>
#include <windows.h>
#define MAX_PRODUCTS 10
#define MAX_RECEIPT 10
typedef struct {
    char barcode[5];
    char name[50];
    int price;
    int discount;
} Product;
typedef struct {
    int productIndex;
    int quantity;
} ReceiptItem;
int findProduct(Product products[], int count, char barcode[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].barcode, barcode) == 0) {
            return i;
        }
    }
    return -1;
}
void showProduct(Product product) {
    printf("\nИнформация о товаре:\n");
    printf("Штрих-код: %s\n", product.barcode);
    printf("Наименование: %s\n", product.name);
    printf("Цена: %d руб.\n", product.price);
    printf("Скидка: %d%%\n", product.discount);
}
void addToReceipt(ReceiptItem receipt[],
                  int *receiptCount, int productIndex) {

    for (int i = 0; i < *receiptCount; i++) {
        if (receipt[i].productIndex == productIndex) {
            receipt[i].quantity++;
            printf("Количество товара увеличено.\n");
            return;
        }
    }
    if (*receiptCount < MAX_RECEIPT) {
        receipt[*receiptCount].productIndex = productIndex;
        receipt[*receiptCount].quantity = 1;
        (*receiptCount)++;

        printf("Товар добавлен в чек.\n");
    }
    else {
        printf("Чек переполнен\n");
    }
}
int calculateItemCost(Product product, int quantity) {
    int discountPerItem =
        (product.price * product.discount + 50) / 100;

    int finalPrice = product.price - discountPerItem;

    return finalPrice * quantity;
}
void calculateTotal(Product products[], ReceiptItem receipt[],
                    int receiptCount) {
    int total = 0;
    int totalDiscount = 0;
    int finalTotal = 0;
    for (int i = 0; i < receiptCount; i++) {
        Product product = products[receipt[i].productIndex];
        int quantity = receipt[i].quantity;

        total += product.price * quantity;

        int discountPerItem =
            (product.price * product.discount + 50) / 100;

        totalDiscount += discountPerItem * quantity;
    }
    finalTotal = total - totalDiscount;
    printf("\nОбщая стоимость: %d руб.\n", total);
    printf("Суммарная скидка: %d руб.\n", totalDiscount);
    printf("Итого к оплате: %d руб.\n", finalTotal);
}
void printReceipt(Product products[], ReceiptItem receipt[],
                  int receiptCount) {
    if (receiptCount == 0) {
        printf("\nЧек пуст. Сначала добавьте товар.\n");
        return;
    }
    printf("%-20s %7s %5s %8s\n",
           "Товар", "Цена", "Кол.", "Сумма");
    for (int i = 0; i < receiptCount; i++) {
        Product product = products[receipt[i].productIndex];
        int quantity = receipt[i].quantity;
        int cost = calculateItemCost(product, quantity);
        printf("%-20s %7d %5d %8d\n",
               product.name,
               product.price,
               quantity,
               cost);

        printf("Скидка: %d%%\n", product.discount);
    }
    calculateTotal(products, receipt, receiptCount);
}
int main() {
    Product products[MAX_PRODUCTS] = {
        {"1234", "Хлеб", 50, 5},
        {"2345", "Молоко", 90, 10},
        {"3456", "Сыр", 350, 15},
        {"4567", "Масло", 180, 20},
        {"5678", "Яблоки", 120, 7},
        {"6789", "Шоколад", 100, 25},
        {"7890", "Чай", 250, 30},
        {"8901", "Кофе", 450, 12},
        {"9012", "Сахар", 80, 5},
        {"0123", "Печенье", 150, 10}
    };
    ReceiptItem receipt[MAX_RECEIPT];
    int productCount = 10;
    int receiptCount = 0;
    int scannedProduct = -1;
    int choice;
    char barcode[5];
    do {
        printf("\nМЕНЮ:\n");
        printf("1. Сканировать товар\n");
        printf("2. Вывести описание товара\n");
        printf("3. Добавить товар в чек\n");
        printf("4. Сформировать чек\n");
        printf("5. Рассчитать итоговую сумму\n");
        printf("0. Выход\n");
        printf("\nВыберите действие: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Введите штрих-код: ");
                scanf("%4s", barcode);
                if (strlen(barcode) != 4 ||
                    barcode[0] < '0' || barcode[0] > '9' ||
                    barcode[1] < '0' || barcode[1] > '9' ||
                    barcode[2] < '0' || barcode[2] > '9' ||
                    barcode[3] < '0' || barcode[3] > '9') {
                    printf("Некорректный штрих-код!\n");
                    scannedProduct = -1;
                    break;
                }
                scannedProduct =
                    findProduct(products, productCount, barcode);

                if (scannedProduct == -1) {
                    printf("Товар не найден!\n");
                }
                else {
                    printf("Товар отсканирован!\n");
                }
                break;
            case 2:
                if (scannedProduct == -1) {
                    printf("отсканируйте товар!\n");
                }
                else {
                    showProduct(products[scannedProduct]);
                }
                break;
            case 3:
                if (scannedProduct == -1) {
                    printf("отсканируйте товар!\n");
                }
                else {
                    addToReceipt(receipt, &receiptCount,
                                 scannedProduct);
                    scannedProduct = -1;
                }
                break;
            case 4:
                printReceipt(products, receipt, receiptCount);
                break;
            case 5:
                if (receiptCount == 0) {
                    printf("Чек пуст\n");
                }
                else {
                    calculateTotal(products, receipt, receiptCount);
                }
                break;
            case 0:
                printf("Работа завершена.\n");
                break;
            default:
                printf("Неверный пункт меню\n");
        }
    } while (choice != 0);
    return 0;
}