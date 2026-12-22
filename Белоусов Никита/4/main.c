#include <stdio.h>

typedef struct
{
    char barcode[4];
    char name[20];
    int price;
    int discount;
} product;

int check_barcode(char barcode[4], product* catalogue, int catalogue_length)
{
    for(int i = 0; i < catalogue_length; ++i)
    {
        int valid = 1;
        for(int j = 0; j < 4; ++j)
        {
            if (barcode[j] != catalogue[i].barcode[j])
            {
                valid = 0;
                break;
            }
        }
        if (valid)
            return i;
    }
    return -1;
}

int main()
{
    int catalogue_length = 7;
    product catalogue[] = 
    {
        {"1234", "Bread", 49, 10},
        {"2345", "Milk", 99, 15},
        {"3456", "Sausage", 149, 5},
        {"4567", "Chocolate", 129, 30},
        {"5678", "Cracker", 119, 20},
        {"6789", "Tea", 79, 25},
        {"7890", "Marmalade", 259, 2}
    };

    printf("\nELECTRONIC TILL\n\n");
    printf("1. Scan the item\n");
    printf("2. Display the description of the scanned item\n");
    printf("3. Add product details to the receipt\n");
    printf("4. Generate a receipt for the purchase\n");
    printf("5. Calculate the total amount due\n");
    printf("0. Exit\n");

    int product_index = -1;
    
    int receipt[catalogue_length];
    for (int i = 0; i < catalogue_length; ++i)
       receipt[i] = 0;
    
    int at_least_one_product = 0;

    while (1)
    {
        int active_operation = -1;
        while (active_operation < 0 || active_operation > 5)
        {
            printf("\nSelect an operation: ");
            scanf("%d", &active_operation);
        }

        if (active_operation == 0)
        {
            printf("Good bye\n");
            break;
        }

        char user_barcode[4] = "0000";

        while (getchar() != '\n');

        if (active_operation == 1)
        {
            do
            {
                printf("Enter the barcode: ");
                
                int i = 0;
                int ch;
                while ((ch = getchar()) != '\n')
                {
                    if (i < 4 && ch <= '9' && ch >= '0')
                        user_barcode[i] = ch;
                    ++i;
                }
            } while ((product_index = check_barcode(user_barcode, &catalogue[0], catalogue_length)) == -1);

            printf("Product scanned\n");
        }

        if (active_operation == 2)
        {
            if (product_index == -1)
            {
                printf("Firstly scan the product\n");
                continue;
            }
            else
            {
                printf("PRODUCT DESCRIPTION\n");
                printf("Name: %s\n", catalogue[product_index].name);
                printf("Price per unit: %d\n", catalogue[product_index].price);
                printf("Discount: %d%%\n", catalogue[product_index].discount);
            }
        }

        if (active_operation == 3)
        {
            if (product_index == -1)
            {
                printf("Firstly scan the product\n");
                continue;
            }
            else
            {
                ++receipt[product_index];
                at_least_one_product = 1;
                printf("The product \"%s\" has been added to receipt\n", catalogue[product_index].name);
            }
        }

        if (active_operation == 4)
        {
            if (!at_least_one_product)
            {
                printf("Firstly add one product\n");
                continue;
            }
            else
            {
                int total_price = 0;
                int total_discount = 0;

                printf("RECEIPT\n");
                for(int i = 0; i < catalogue_length; ++i)
                {
                    if (receipt[i] != 0)
                    {
                        int sum_price = receipt[i] * catalogue[i].price;
                        printf("%s - %d rub - %d pcs - %d rub\n", catalogue[i].name, catalogue[i].price, receipt[i], sum_price);
                        total_price += sum_price;
                        total_discount += (catalogue[i].price * catalogue[i].discount * receipt[i]) / 100;
                    }
                }
                printf("\nTotal price of products: %d\n", total_price);
                printf("Total discount: %d\n", total_discount);
                printf("Total amount due: %d\n", (total_price - total_discount));
            }
        }

        if(active_operation == 5)
        {
            if (!at_least_one_product)
            {
                printf("Firstly add one product\n");
                continue;
            }
            else
            {
                int total_price = 0;
                int total_discount = 0;

                for(int i = 0; i < catalogue_length; ++i)
                {
                    if (receipt[i] != 0)
                    {
                        int sum_price = receipt[i] * catalogue[i].price;
                        total_price += sum_price;
                        total_discount += (catalogue[i].price * catalogue[i].discount * receipt[i]) / 100;
                    }
                }

                printf("Total amount due, including all discounts: %d\n", (total_price - total_discount));
            }
        }
    }

    return 0;
}