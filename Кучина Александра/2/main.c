#include<stdio.h>
#include<stdlib.h>
#include<time.h>
int main(void) {
	srand(time(NULL));
	int i;
	char k;
	int min = 0;
	int max = 1000;
	i = rand() % max;
	printf(" %d", i);
	while (1) {
		printf("\ndid i guess (>, <, =)");
		scanf(" %c", &k);
		if (k == '<') {
			max = i-1;
			i = rand() % (max-min)+min;
			printf(" %d", i);
			continue;
		}
		if (k == '>') {
			min = i+1;
			i = rand() % (max - min) + min;
			printf(" %d", i);
			continue;
		}
			if (k != '>' && k != '<' && k != '=') {
				printf("The wrong character was entered\n");
				printf(" %d", i);
				continue;
			}
		if (k == '=') {
			printf("i guessed");
			break;
		}
		
	}
  return 0;
}
