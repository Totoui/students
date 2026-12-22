#include <limits.h>
#include <stdio.h>
#include <string.h>

#define CODE_DIGITS 4

typedef struct
{
    char Code[CODE_DIGITS];
    const char *Title;
    int Rubles;
    int PercentOff;
} Item;

static const Item Products[] = {
    {{'0', '1', '2', '3'}, "Bread", 50, 10},
    {{'1', '2', '3', '4'}, "Milk", 95, 15},
    {{'2', '4', '0', '1'}, "Cheese", 180, 5},
    {{'3', '4', '1', '2'}, "Chocolate", 125, 20},
    {{'4', '0', '5', '3'}, "Tea", 200, 30},
    {{'5', '1', '2', '4'}, "Apples", 85, 7}
};

enum { PRODUCT_COUNT = sizeof Products / sizeof Products[0] };

static int ReadLine(char Text[], int Limit)
{
    int Length = 0;
    int Symbol;

    while ((Symbol = getchar()) != '\n' && Symbol != EOF)
    {
        if (Length < Limit)
        {
            Text[Length++] = (char)Symbol;
        } else {
            Length = Limit + 1;
        }
    }
    if (Length == 0 && Symbol == EOF)
    {
        return -1;
    }
    return Length;
}

static int ScanItem(int *Scanned)
{
    char EnteredCode[CODE_DIGITS];

    *Scanned = -1;
    printf ("Enter the four-digit barcode: ");
    fflush(stdout);
    int Length = ReadLine(EnteredCode, CODE_DIGITS);
    if (Length < 0)
    {
        return 0;
    }
    if (Length != CODE_DIGITS)
    {
        printf ("The barcode must contain exactly four digits.\n");
        return 1;
    }
    for (int Position = 0; Position < CODE_DIGITS; Position++)
    {
        if (EnteredCode[Position] < '0' || EnteredCode[Position] > '9')
        {
            printf ("The barcode must contain exactly four digits.\n");
            return 1;
        }
    }
    for (int Slot = 0; Slot < PRODUCT_COUNT; Slot++)
    {
        if (memcmp(EnteredCode, Products[Slot].Code, CODE_DIGITS) == 0)
        {
            *Scanned = Slot;
            printf ("Item scanned.\n");
            return 1;
        }
    }
    printf ("No item has that barcode.\n");
    return 1;
}

static void ShowItem(int Scanned)
{
    Item Selected = Products[Scanned];
    printf ("Barcode: %.4s\n", Selected.Code);
    printf ("Item: %s\n", Selected.Title);
    printf ("Unit price: %d rub\n", Selected.Rubles);
    printf ("Discount: %d%%\n", Selected.PercentOff);
}

static void ShowPurchase(const int Quantity[], int PrintReceipt)
{
    long long Subtotal = 0;
    long long Savings = 0;

    for (int Slot = 0; Slot < PRODUCT_COUNT; Slot++)
    {
        long long LineCost = (long long)Quantity[Slot] * Products[Slot].Rubles;
        Subtotal += LineCost;
        Savings += LineCost * Products[Slot].PercentOff / 100;
    }
    if (Subtotal == 0)
    {
        printf ("Add at least one item first.\n");
        return;
    }
    if (PrintReceipt)
    {
        printf ("\nReceipt: item - unit price - quantity - line total\n");
        for (int Slot = 0; Slot < PRODUCT_COUNT; Slot++)
        {
            if (Quantity[Slot] > 0)
            {
                printf ("%s - %d rub - %d pcs - %lld rub\n", Products[Slot].Title,
                        Products[Slot].Rubles, Quantity[Slot],
                        (long long)Quantity[Slot] * Products[Slot].Rubles);
            }
        }
        printf ("Subtotal: %lld rub\n", Subtotal);
        printf ("Total discount: %lld rub\n", Savings);
    }
    printf ("Amount due: %lld rub\n", Subtotal - Savings);
}

int main(void)
{
    int Scanned = -1;
    int Quantity[PRODUCT_COUNT] = {0};
    char Choice[1];

    printf ("Electronic Cash Register\n");
    printf ("1 - Scan an item\n2 - Show the scanned item\n3 - Add the item to the receipt\n");
    printf ("4 - Print the receipt\n5 - Show the amount due\n0 - Exit\n");

    for (;;)
    {
        printf ("\nSelect an operation: ");
        fflush(stdout);
        int Length = ReadLine(Choice, 1);
        if (Length < 0 || (Length == 1 && Choice[0] == '0'))
        {
            return 0;
        }
        if (Length != 1 || Choice[0] < '1' || Choice[0] > '5')
        {
            printf ("Choose an operation from 0 to 5.\n");
            continue;
        }
        if (Choice[0] == '1')
        {
            if (!ScanItem(&Scanned))
            {
                return 0;
            }
        } else if (Choice[0] == '2' || Choice[0] == '3')
        {
            if (Scanned < 0)
            {
                printf ("Scan an item first.\n");
            } else if (Choice[0] == '2')
            {
                ShowItem(Scanned);
            } else if (Quantity[Scanned] == INT_MAX)
            {
                printf ("The maximum quantity for this item has been reached.\n");
            } else {
                Quantity[Scanned]++;
                printf ("%s added to the receipt.\n", Products[Scanned].Title);
            }
        } else {
            ShowPurchase(Quantity, Choice[0] == '4');
        }
    }
}
