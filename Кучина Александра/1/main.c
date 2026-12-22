#include<stdio.h>
#include<locale.h>
int main() {
	int h = 0; // координаты высоты шкафа
	int w = 0; //  ширина шкафа
	int d = 0; // глубина шкафа
	double wall = 1.5; // толщина стенок шкафа
	double door = 1.0; // двери
	double back = 0.5; // толщина задней стенки
	int k = 0; // количество полок
	double m_dvp = 0.85;// плотность в г/см^3
	double m_dsp = 0.65; // плотность в г/см^3
	double tree = 0.60;//плотность дерева
	double M; // масса
	setlocale(LC_ALL, "Russian");
	while (1) {
		printf("Введите параметры шкафа: высота, ширина, глубина\n");
		scanf("%d %d %d", &h, &w, &d);
		if (h < 180 || h>220 || w < 80 || w>120 || d<50 || d>90) {
			printf("Вы ввели неправильные значения\n");
			continue;
		}
		break;
	}
	k = h / 40;//количество полок
	M = (h * w * back * m_dvp) + (2.0 * h * d * wall * m_dsp) + (2.0 * w * d * wall * m_dsp) + (h * w * door * tree) + (k * w * d * wall * m_dsp);
	printf("\nМасса шкафа=");
	printf("%f грамм", M);
  return 0;
}
