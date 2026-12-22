#include <stdio.h>
#include <string.h>
int main() {
    char codes[5][5] = { "1111", "2222", "3333", "4444", "5555" };
    char names[5][20] = { "Milk", "Bread", "Apple", "Juice", "Cheese" };
    int prices[5] = {100, 50, 80, 150, 250};
    int discounts[5] = {10, 5, 20, 15, 30};
    int counts[5] = {0, 0, 0, 0, 0};
    char scan[5];
    int last_found = -1;
    int choice = 0;
    while (choice != 5) {
        printf("\n--- MENU ---\n");
        printf("1. Scan item (enter 4-digit code)\n");
        printf("2. Show last scanned item description\n");
        printf("3. Add last scanned item to receipt\n");
        printf("4. Print receipt\n");
        printf("5. Calculate final total and exit\n");
        printf("Your choice: ");
        scanf_s("%d", &choice);

        if (choice == 1) {
            printf("Enter barcode (e.g. 1111, 2222, 3333, 4444, 5555): ");
            scanf_s("%s", scan, 5);

            last_found = -1;
            for (int i = 0; i < 5; i++) {
                if (strcmp(codes[i], scan) == 0) {
                    last_found = i;
                }
            }

            if (last_found != -1) {
                printf("Scanned successfully!\n");
            }
            else {
                printf("Item not found!\n");
            }
        }
        else if (choice == 2) {
            if (last_found != -1) {
                printf("Name: %s | Price: %d rub | Discount: %d%%\n",
                    names[last_found], prices[last_found], discounts[last_found]);
            }
            else {
                printf("Scan an item first!\n");
            }
        }
        else if (choice == 3) {
            if (last_found != -1) {
                counts[last_found]++;
                printf("Added %s to receipt!\n", names[last_found]);
            }
            else {
                printf("Scan an item first!\n");
            }
        }
        else if (choice == 4 || choice == 5) {
            int total_cost = 0;
            int total_discount = 0;

            printf("\n--- RECEIPT ---\n");
            for (int i = 0; i < 5; i++) {
                if (counts[i] > 0) {
                    int item_sum = prices[i] * counts[i];
                    int item_disc = (item_sum * discounts[i]) / 100;

                    printf("%s - %d rub - %d pcs - %d rub\n",
                        names[i], prices[i], counts[i], item_sum);

                    total_cost = total_cost + item_sum;
                    total_discount = total_discount + item_disc;
                }
            }
            printf("Total without discount: %d rub\n", total_cost);
            printf("Total discount: %d rub\n", total_discount);
            printf("Final amount to pay: %d rub\n", total_cost - total_discount);
        }
    }
    return 0;
}
