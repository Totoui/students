#include <stdio.h>
#include <string.h>
int main() {
    char codes[5][5] = {"1122", "1211", "2111", "1221", "2221"};
    char names[5][20] = { "Lemon", "Pizza", "Soda", "Milk", "Cake"};
    int prices[5] = {100, 50, 80, 150, 250};
    int discount[5] = {10, 5, 20, 15, 30};
    int counts[5] = {0, 0, 0, 0, 0};
    char scan[5];
    int last_found = -1;
    int choice = 0;
    while (choice != 5){
        printf("1. Scan item\n");
        printf("2. Show last scanned item description\n");
        printf("3. Add last scanned item to receipt\n");
        printf("4. Print receipt\n");
        printf("5. Calculate final total and exit\n");
        printf("Your choice: ");
        scanf_s("%d", &choice);

        if (choice == 1){
            printf("Enter barcode (e.g. 1122, 1211, 2111, 1221, 2221): ");
            scanf_s("%s", scan, 5);

            last_found = -1;
            for (int i = 0; i < 5; i++){
                if (strcmp(codes[i], scan) == 0) {
                    last_found = i;

                }
            }
            if (last_found != -1){
                printf("Scanned succesfully!\n");
            }
            else{
                printf("Item not found!\n");
            }
        }
        else if (choice == 2){
            if (last_found != -1){
                printf("Name: %s | Price: %d rub | Discount: %d%%\n",
                names[last_found], prices[last_found], discount[last_found]);
            }
            else{
                printf("Scan an item first!\n");
            }
        }
        else if (choice == 3){
            if (last_found != -1){
                counts[last_found]++;
                printf("Added %s to receceipt!\n", names [last_found]);
            }
            else{
                printf("Scan an item first!\n");
            }
        }
        else if (choice == 4 || choice == 5){
            int total_cost = 0;
            int total_discount = 0;

            printf("\nRECEIPT\n");
            for (int i = 0; i < 5; i++){
                if (counts[i] >0){
                    int item_sum = prices[i] * counts[i];
                    int item_disc = (item_sum * discount[i])/ 100;

                    printf("%s - %d pcs - %d rub\n",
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
