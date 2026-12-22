#include "taylor.h"
#include <math.h>
#include <stdio.h>


int main() {
    
    int choice;
    printf("Vibirete function: 1 - sin, 2 - cos, 3 - exp, 4 - (1+x)^1/2\n");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2 && choice != 3 && choice != 4)) {
        printf("Neverniy simvol\n");
        return 0;
    }


    double (*taylor)(double, double, int, int*) = NULL;
    double (*math)(double) = NULL;
    int steps = 0;

    switch (choice) {
        case 1:
            taylor = taylor_sin;
            math = sin;
            break;
        case 2:
            taylor = taylor_cos;
            math = cos;
            break;
        case 3:
            taylor = taylor_exp;
            math = exp;
            break;
        case 4:
            taylor = taylor_sqrt;
            math = rit_sqrt;
            break;
        default:
            printf("Neverniy simvol!\n");
            return 0;
    }

    

    double x;
    printf("Vvedite znachenie peremennoy - \n");
    scanf("%lf", &x);
    
    if (choice == 4 && (x <= -1.0 || x > 1.0)) {
            printf("Oshibka: dlya (1+x)^1/2 x dolzhen byt v (-1; 1]!\n");
            return 0;
        }
        
    int ans;
    printf("Vibirite rejim: 1 - utochnenie, 2 - tablica\n");
    if (scanf("%d", &ans) != 1 || (ans != 1 && ans != 2)) {
        printf("Neverniy simvol\n");
        return 0;
    }

    

    switch(ans) {
        case 1:{

            int N;
            printf("Vvedite kolichestvo chlenov (1 - 1000) - \n");
            if (scanf("%d", &N) != 1 || (N > 1000 && N < 1)) {
                printf("Neverniy simvol \n");//as you wish
                return 0; 
            }
            
            
            double esp;
            printf("Vvedite tochnost( >=0.000001) - \n");
            if (scanf("%lf", &esp) != 1 || (esp < 0.000001)) {
                printf("Neverniy simvol\n");
                return 0;
            }


            double approx = taylor(x, esp, N, &steps);
            double truth = math(x);
            
            printf("%-10.6lf - approximation, %-10.6lf - the truth, %-10.6lf, %d", approx, truth, fabs(truth - approx), steps);
            break;
        }

        case 2:{
            int n_max;
            printf("Vvedite kolichestvo strok(1-25) - \n");
            if (scanf("%d", &n_max) != 1 || (n_max > 25) || (n_max < 1)) {
                printf("Neverniy simvol \n");
                return 0;
            }
            double m_val = math(x);
            printf("Etalonnoe znachenie: %.10lf\n\n", m_val);
            printf("Number | Value | Difference\n");
            for (int i = 1; i <= n_max; i++) {
                double val = taylor(x, -1.0, i, &steps);
                printf("%-6d | %-10.8lf | %-10.10lf \n", i, val , fabs(val - m_val));
            }
            
            break;
        }

        default:
            printf("Neverniy simvol!\n");
            return 0;
    } 

    return 0;

}