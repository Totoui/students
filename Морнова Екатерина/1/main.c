#include <stdio.h>
int main(){
    double h_sm, w_sm, d_sm;
    double p_dvp, p_dsp, p_wood;
    const double l_1=0.005;
    const double l_2=0.015;
    const double l_3=0.001;
    printf("Enter the h (180-220 sm), w (80-120 sm) and d (50-90 sm): \n"); 
    if (scanf("%lf %lf %lf", &h_sm, &w_sm, &d_sm)!=3){
        printf("Input error\n");
        return 1;
    }
    printf("Enter the material densities(DVP, DSP, wood) in kg/m^3: \n"); 
    if (scanf("%lf %lf %lf", &p_dvp, &p_dsp, &p_wood)!=3){
        printf("Input error\n");
        return 1;
    }
    double h=h_sm/100;
    double w=w_sm/100;
    double d=d_sm/100;
    //Накладная задняя стенка
    double v_1=h*w*l_1;
    double m_1=p_dvp*v_1;
    //Обе боковины
    double v_2=h*d*l_2;
    double m_2=v_2*p_dsp;
    //Крышки
    double v_3=w*d*l_2;
    double m_3=v_3*p_dsp;
    //Двери
    double v_4=h*w*l_3;
    double m_4=v_4*p_wood;
    //Количество полок
    int n=(int)(h/0.4-1);
    if (n<0){
        n=0;
    }
    //Ширина полки
    double w_5=w-2*l_2;
    double v_5=w_5*l_2*(d-l_1);
    double m_5=v_5*p_dsp;

    double M=m_1+2*m_2+2*m_3+m_4+n*m_5;
    printf("The total weight: %.2f kg", M);
    return 0;
}
