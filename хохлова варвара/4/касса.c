#include <stdio.h>
#include <string.h>
#include <math.h>

// Тут структура товара
struct Product
{
    char barcode[5]; // Штрих-код из четырех символов
    char name[30];   // Название товара
    int price;       // Цена за одну единицу
    int discount;    // Скидка в процентах
};

int main()
{
    struct Product products[5] =
    {
        {"1234", "Хлеб", 50, 5},
        {"2345", "Молоко", 90, 10},
        {"3456", "Сыр", 300, 15},
        {"4567", "Сок", 120, 20},
        {"5678", "Шоколад", 150, 25}
    };

    int cartProduct[100];  
    int cartQuantity[100];

    int cartCount = 0; 

    int scannedProduct = -1;

    int choice; 
    do
    {
        printf("\n===== ЭЛЕКТРОННАЯ КАССА =====\n");
        printf("1. Сканировать товар\n");
        printf("2. Вывести описание товара\n");
        printf("3. Добавить товар в чек\n");
        printf("4. Сформировать чек\n");
        printf("5. Рассчитать итоговую сумму\n");
        printf("0. Выход\n");

        printf("Выберите операцию: ");
        scanf("%d", &choice);

        char code[100];
        int found = -1;

        switch (choice)
        {
            case 1:
            {
                printf("Введите штрих-код из 4 цифр: ");
                scanf("%99s", code);

                if (strlen(code) != 4)
                {
                    printf("Ошибка! Штрих-код должен содержать 4 цифры.\n");
                    break;
                }

                int valid = 1;

                for (int i = 0; i < 4; i++)
                {
                    if (code[i] < '0' || code[i] > '9')
                    {
                        valid = 0;
                    }
                }

                if (!valid)
                {
                    printf("Ошибка! Штрих-код должен содержать только цифры.\n");
                    break;
                }

                for (int i = 0; i < 5; i++)
                {
                    int match = 1;

                    for (int j = 0; j < 4; j++)
                    {
                        if (products[i].barcode[j] != code[j])
                        {
                            match = 0;
                        }
                    }

                    if (match)
                    {
                        found = i;
                        break;
                    }
                }

                if (found != -1)
                {
                    scannedProduct = found;
                    printf("Товар успешно отсканирован!\n");
                }
                else
                {
                    scannedProduct = -1;
                    printf("Товар не найден!\n");
                }

                break;
            }

            case 2:
            {
                if (scannedProduct == -1)
                {
                    printf("Сначала отсканируйте товар!\n");
                }
                else
                {
                    printf("\nОписание товара:\n");

                    printf("Название: %s\n",
                           products[scannedProduct].name);

                    printf("Цена: %d руб.\n",
                           products[scannedProduct].price);

                    printf("Скидка: %d%%\n",
                           products[scannedProduct].discount);
                }

                break;
            }

            case 3:
            {
                if (scannedProduct == -1)
                {
                    printf("Сначала отсканируйте товар!\n");
                    break;
                }

                int position = -1;

                for (int i = 0; i < cartCount; i++)
                {
                    if (cartProduct[i] == scannedProduct)
                    {
                        position = i;
                        break;
                    }
                }

                if (position != -1)
                {
                    cartQuantity[position]++;
                }
                else
                {
                    cartProduct[cartCount] = scannedProduct;
                    cartQuantity[cartCount] = 1;
                    cartCount++;
                }

                printf("Товар добавлен в чек!\n");

                scannedProduct = -1;

                break;
            }

            case 4:
            {
                if (cartCount == 0)
                {
                    printf("Чек пуст! Сначала добавьте товары.\n");
                    break;
                }

                int totalCost = 0;
                int totalDiscount = 0;

                printf("\n========== ЧЕК ==========\n");

                for (int i = 0; i < cartCount; i++)
                {
                    int index = cartProduct[i];

                    int cost = products[index].price *
                               cartQuantity[i];

                    int discount = round(
                        cost * products[index].discount / 100.0
                    );

                    totalCost += cost;
                    totalDiscount += discount;

                    printf("\nНаименование: %s\n",
                           products[index].name);

                    printf("Цена за единицу: %d руб.\n",
                           products[index].price);

                    printf("Количество: %d\n",
                           cartQuantity[i]);

                    printf("Общая стоимость: %d руб.\n",
                           cost);
                }

                int finalCost = totalCost - totalDiscount;

                printf("\n-------------------------\n");
                printf("Общая стоимость: %d руб.\n", totalCost);

                printf("Суммарная скидка: %d руб.\n",
                       totalDiscount);

                printf("ИТОГО К ОПЛАТЕ: %d руб.\n", finalCost);

                printf("=========================\n");

                break;
            }

            case 5:
            {
                if (cartCount == 0)
                {
                    printf("Нет товаров для расчета!\n");
                    break;
                }

                int totalCost = 0;
                int totalDiscount = 0;

                for (int i = 0; i < cartCount; i++)
                {
                    int index = cartProduct[i];

                    int cost = products[index].price *
                               cartQuantity[i];

                    int discount = round(
                        cost * products[index].discount / 100.0
                    );

                    totalCost += cost;
                    totalDiscount += discount;
                }

                int finalCost = totalCost - totalDiscount;

                printf("\nОбщая стоимость: %d руб.\n",
                       totalCost);

                printf("Суммарная скидка: %d руб.\n",
                       totalDiscount);

                printf("К оплате: %d руб.\n", finalCost);

                break;
            }

            case 0:
            {
                printf("Работа кассы завершена.\n");
                break;
            }

            default:
            {
                printf("Неверный номер операции!\n");
            }
        }

    } while (choice != 0);

    return 0;
}