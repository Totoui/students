#include <stdio.h>
#include <ctype.h>
#include <locale.h>


char is_separator(char c) {
    return (c == ' ' || c == '.' || c == '!' || c == '?' || c == ',' || c == '|' || c == '/' || c == '?' || c == '\t');
}




int main() {
    setlocale(LC_ALL, "Rus");

    int c;
    int in_num = 0;
    int counter = 0;
    int in_word = 0;
    int word_counter = 0;

    printf("Vvedite chto-nibud = \n");
    while((c = getchar()) != '\n') {
        if (isdigit(c)) {
            in_word = 0;
            if (in_num != 1) {
                counter++;
            }
            in_num = 1;
        } else if (is_separator(c)) {
            in_word = 0;
            in_num = 0;
        } else {
            in_num = 0;
            if (in_word != 1) {
                word_counter++;
            }
            in_word = 1;
        }
    }

    printf("Number counts = %d\n", counter );
    printf("Words counts = %d\n", word_counter );
    return 0;
}  