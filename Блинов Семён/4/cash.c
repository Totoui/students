#include <locale.h>
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char code[5];
    char name[32];
    int price;
    int discount;
} Product;

typedef struct {
    Product item;
    int qty;
} ReceiptRow;

static void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int valid_code(const char *s) {
    if (strlen(s) != 4) return 0;
    for (int i = 0; i < 4; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
    }
    return 1;
}

static const Product *find_product(const Product *cat, int n, const char *code) {
    for (int i = 0; i < n; i++) {
        if (strcmp(cat[i].code, code) == 0) return &cat[i];
    }
    return NULL;
}

int main(void) {
    setlocale(LC_ALL, "");

    Product catalog[] = {
        {"0001", "Хлеб", 60, 5},
        {"0002", "Молоко", 90, 10},
        {"0003", "Сыр", 400, 15},
        {"0004", "Кофе", 500, 20}
    };
    int cat_size = 4;

    ReceiptRow receipt[MAX_ITEMS];
    int rows = 0;

    const Product *last = NULL;
    int cmd = -1;

    while (1) {
        printf("\n1 - сканировать\n2 - описание\n3 - в чек\n4 - чек\n5 - итог\n0 - выход\n> ");
        if (scanf("%d", &cmd) != 1) {
            clear_line();
            printf("Нужно число\n");
            continue;
        }
        clear_line();

        if (cmd == 0) break;

        if (cmd == 1) {
            char code[16];
            printf("Штрих-код (4 цифры): ");
            if (scanf("%15s", code) != 1 || !valid_code(code)) {
                clear_line();
                printf("Неверный штрих-код\n");
                continue;
            }
            clear_line();
            last = find_product(catalog, cat_size, code);
            if (!last) {
                printf("Не найдено\n");
            } else {
                printf("Ок: %s\n", last->name);
            }
        } else if (cmd == 2) {
            if (!last) {
                printf("Сначала отсканируй товар\n");
            } else {
                printf("%s | %s | %d руб | скидка %d%%\n",
                       last->code, last->name, last->price, last->discount);
            }
        } else if (cmd == 3) {
            if (!last) {
                printf("Нечего добавлять\n");
                continue;
            }
            int found = 0;
            for (int i = 0; i < rows; i++) {
                if (strcmp(receipt[i].item.code, last->code) == 0) {
                    receipt[i].qty++;
                    found = 1;
                    break;
                }
            }
            if (!found && rows < MAX_ITEMS) {
                receipt[rows].item = *last;
                receipt[rows].qty = 1;
                rows++;
            }
            printf("Добавлено\n");
        } else if (cmd == 4) {
            if (rows == 0) {
                printf("Чек пуст\n");
                continue;
            }
            printf("\n--- ЧЕК ---\n");
            for (int i = 0; i < rows; i++) {
                int sum = receipt[i].item.price * receipt[i].qty;
                int disc = (sum * receipt[i].item.discount + 50) / 100;
                printf("%s - %d - %d - %d\n",
                       receipt[i].item.name,
                       receipt[i].item.price,
                       receipt[i].qty,
                       sum - disc);
            }
        } else if (cmd == 5) {
            if (rows == 0) {
                printf("Чек пуст\n");
                continue;
            }
            int total = 0;
            int total_disc = 0;
            for (int i = 0; i < rows; i++) {
                int sum = receipt[i].item.price * receipt[i].qty;
                int disc = (sum * receipt[i].item.discount + 50) / 100;
                total += sum;
                total_disc += disc;
            }
            printf("Сумма: %d, скидка: %d, к оплате: %d\n",
                   total, total_disc, total - total_disc);
        } else {
            printf("Нет такого пункта\n");
        }
    }

    return 0;
}
