#include <stdio.h>
int main() {
    int chislo;
    int low=1;
    int high=1000;
    int guess;
    char answer;
    int tries=0;
    printf("Print a number from 1 to 1000: ");
    scanf("%d", &chislo);
    
    while (low <= high) {
        guess = (low + high)/2;
        tries++;
        printf("number? %d (>, <, =):", guess);
        scanf(" %c", &answer);

        if (answer=='=') {
            printf("tries: %d\n", tries);
            break;} 
        else if (answer=='>') {
            low=guess+1;} 
        else if (answer=='<') {
            high=guess-1;}
    }
    return 0;
}