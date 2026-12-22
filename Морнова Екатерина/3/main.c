#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
int main(){
    int n;
    int p;
    srand((unsigned int)time(NULL));
    int digits[10]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int i = 0; i< 10; i++){
        int j = rand() % 10;
        int t = digits[i];
        digits[i] = digits[j];
        digits[j] = t;
    }
    if (digits[0] == 0) {
        int t = digits [5];
        digits[5] = digits[0];
        digits[0] = t;
    }
    printf("Enter number (from 2 to 5):\n");
    scanf_s("%d", &n);
    printf("Secret number:");
    for (int i = 0; i < n; i++){
        printf("%d", digits[i]);
    }
    printf("\n");
    printf("The number is guessed. Try to guess: \n");
    int cnt_bull = 0;
    int cnt_cow = 0;
    while(cnt_bull !=n){
        cnt_bull = 0;
        cnt_cow = 0;
        scanf_s("%d", &p);
        int guess[5];
        int t = p;
        for (int i = n - 1; i >= 0; i--){
            guess[i] = t % 10;
            t = t / 10;
        }
        for (int i = 0; i < n; i++){
            if (digits[i] == guess[i]){
                cnt_bull++;
            }
            else{
                for (int j = 0; j < n; j++){
                    if (digits[i] == guess[j]){
                        cnt_cow++;
                    }
                }
            }
        }
        printf ("Cows: %d, bulls: %d\n", cnt_cow, cnt_bull);
        if (cnt_bull == n){
            printf("Well done!\n");
        }
        else{
            printf("Improper. Try again: \n");
        }
    }
    return 0;

}
