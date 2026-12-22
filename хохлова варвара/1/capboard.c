#include <stdio.h>
int main() {
    double h, w, d, dsp, dvp, wood; 
    printf("capboard height: (from 180cm to 220cm):");
    scanf("%lf", &h);
    printf("capboard width (from 80cm to 120cm):");
    scanf("%lf", &w);
    printf("capboard depth (from 50cm to 90cm):");
    scanf("%lf", &d);

    printf("density dsp (kg/m3):");
    scanf("%lf", &dsp);
    printf("density dvp (kg/m3):");
    scanf("%lf", &dvp);
    printf("density wood (kg/m3):");
    scanf("%lf", &wood);

    double h_metr=h/100;
    double w_metr=w/100;
    double d_metr=d/100;
    double t_dvp=0.005; 
    double t_dsp=0.015; 
    double t_wood=0.01;  

    double v_zstenka=h_metr*w_metr*t_dvp; 
    double v_bok=2*(h_metr*d_metr*t_dsp);
    double v_kryshki=2*(w_metr*d_metr*t_dsp);
    double v_dveri=h_metr*w_metr*t_wood;
    int kolvo_polok=(int)(h/40); 
    double v_polki=kolvo_polok*(w_metr*d_metr*t_dsp);

    double m_dvp=v_zstenka*dvp;
    double m_dsp=(v_bok+v_kryshki+v_polki)*dsp;
    double m_wood=v_dveri*wood;
    double vsya_massa=m_dvp+m_dsp+m_wood;
    
    printf("shelves: %d\n", kolvo_polok);
    printf("capbord's mass: %lf kg\n", vsya_massa);
    return 0;
}