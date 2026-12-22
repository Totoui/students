#include<stdio.h>
#include<string.h>
#include<locale.h>
#include<stdlib.h>
#include<time.h>

int dlina;
char* number;
char chislo[6];
int k = 0;
int v = 0;
int s = 0;
int main(void)
{
	srand((unsigned)time(NULL));
	setlocale(LC_ALL, "Russian");
	printf("Загадайе длину фигуры (от 2 до 5)");
	scanf("%i", &dlina);
	number = (char*)malloc((dlina +1) * sizeof(char));
	for (int i = 0; i < dlina; i++) {
		if (i == 0) {
			number[i] = '0' + (1+ rand() % 9);
		}
		else {
			number[i] = '0' + (rand() % 10);
		}
	}
	number[dlina] = '\0';
	while (k != dlina) {
		k = 0;
		v = 0;
		printf("Попробуйте угадать число");
		scanf("%s", &chislo, (unsigned)sizeof(chislo));
		int used[6] = { 0 };
		for (int i = 0; i < dlina; i++) {
			if (chislo[i] == number[i]) {
				k++;
				used[i] = 1;
			}
		}
		for (int i = 0; i < dlina; i++) {
			if (chislo[i] == number[i]) {
				continue;
			}
			for (int j = 0; j < dlina;j++){
				if (!used[j] && chislo[i] == number[j]) {
					v++;
					used[j] = 1;
					break;
			    }
		    }
		}
		printf("Количество быков-%i Количество коров-%i\n", k, v);
	}
	printf("%s %s", number, chislo);
	free(number);
}
