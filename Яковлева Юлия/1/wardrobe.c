#include <stdio.h>
#include <stdlib.h>

int main()
{
    int h, w, d; // размеры шкафа в см
    int p_dsp, p_dvp, p_wood; // плотности: ДСП, ДВП, дерево (кг/м3)
    printf("Vvedi h w d i plotnosti DSP DVP derevo:\n");
    scanf("%d %d %d %d %d %d", &h, &w, &d, &p_dsp, &p_dvp, &p_wood);

    if (h < 180 || h > 220 || w < 80 || w > 120 || d < 50 || d > 90) // проверка по условию: если не в допуске
    {
        printf("Wrong data\n");
        system("pause");
        return 1;
    }

    // переводим в метры
    double hm = h / 100.0;
    double wm = w / 100.0;
    double dm = d / 100.0;

    int shelves = h / 40;  // число полок

    double mass = 0.0; //масса

    mass = mass + (hm * wm * 0.005) * p_dvp; // задняя стенка из ДВП (5 мм)

    mass = mass + 2.0 * (hm * dm * 0.015) * p_dsp; // две боковины из ДСП (15 мм)

    mass = mass + 2.0 * (wm * dm * 0.015) * p_dsp; // верх и низ из ДСП (15 мм)

    mass = mass + (hm * wm * 0.01) * p_wood;  // двери из дерева (10 мм)

    mass = mass + shelves * (wm * dm * 0.015) * p_dsp; // полки из ДСП (15 мм)

    printf("Chislo polok: %d\n", shelves);
    printf("Massa shkafa: %.3f kg\n", mass);

    system("pause");
    return 0;
}
