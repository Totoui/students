#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include<string.h>
#include<locale.h>
char tovar[17][100] = {"Хлеб (код 1111)", "Молоко (код 1112)", "Яйца (код 1113)", "Масло (код 1114)", "Сыр (код 1115)", "Творог (код 1116)", "Сок (код 1117)", "Шоколад (код 1118)", "Сахар (код 1119)", "Соль (код 1121)", "Перец (код 1122)", "Чай (код 1123)", "Кофе (код 1124)", "Рис (код 1125)", "Сметана (код 1126)", "Йогурт (код 1127)", "Мармелад (код 1128)"};
int pokupka;
int kod[17] = { 1111, 1112, 1113, 1114, 1115, 1116, 1117, 1118, 1119, 1121, 1122, 1123, 1124, 1125, 1126, 1127, 1128 };
int chek[17] = { 0 };
int cena[17] = { 133, 345, 543, 123, 123, 546, 756, 645, 435, 243, 634, 345, 453, 234, 432, 645, 567 };
int symma[17] = { 0 };
double symma1[17] = { 0 };//Сумма со скидкой
int k = 2;
int s = 0;
int itog = 0;
int d = 0;
double itog1 = 0;
float skidka[17] = { 0.15, 0.2, 0.11, 0.10, 0.05, 0.30, 0.15, 0.2, 0.11, 0.10, 0.05, 0.30, 0.25, 0.03, 0.60, 0.33, 0.15 };
float minus = 0;

int main(void)
{
	setlocale(LC_ALL, "Russian");
	system("chcp 1251>nul");//Ввела для своего удобства
	printf("Товары, которые есть в магазине:");
	for (int i = 0; i <= 16; i++) {
		printf("%s,  ", tovar[i]);
	}
	while (k != 1) {
		k = 2;
		d = 0;
		printf("\nОтсканируйте товар(введите код товара):");
		scanf("%i", &pokupka);
		for (int i = 0; i <= 16; i++) {
			if (pokupka != kod[i]) {
				d += 1;
			}
		}
		if (d == 17) {
			printf("Такого товара в магазине нет");
			continue;
		}
		for (int i = 0; i <= 16; i++) {
			if (pokupka == kod[i]) {
				printf("\nВы отсканировали - %s\n", tovar[i]);
				chek[i] = chek[i] + 1;
			}
		}
		while (k != 0 && k != 1) {
			printf("\nВы отсканировали все товары (введите 1, если да, и 0, если нет)");
			scanf("%i", &k);
			if (k != 1 && k != 0) {
				printf("Вы ввели не то значение");
			}
		}

	}
	for (int i = 0; i <= 16; i++) {
		symma[i] = cena[i] * chek[i];
		symma1[i] = symma[i] - cena[i] * chek[i] * skidka[i];
		minus+=symma[i]-symma1[i];
	}
	printf("Ваш чек:\n");
	for (int i = 0; i <= 16; i++) {
		if (chek[i] != 0) {
			printf("%s ----------------- кол-во %i----- цена %i к.\n", tovar[i], chek[i], symma[i]);
		}
	}
	for (int i = 0; i <= 16; i++) {
		itog = itog + symma[i];
		itog1 = itog1 + symma1[i];
	}
	printf("Cумма: %i копеек\nИтого к оплате (с учётом скидки): %.3f\nСкидка составила %.3f", itog, itog1, minus);
  return 0;
}
