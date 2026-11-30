#include <stdlib.h>
#include<stdio.h>
#include "hra.h"


int main()
{
	int volba;
	while (true) {
		system("color 0f");
		system("cls");
		printf("1 - Hraj\n");
		printf("2 - Statistika\n");
		printf("0 - koniec\n");
		printf("Vybier: ");

		scanf_s(" %d", &volba);

		switch (volba) {
		case 1:
			play();
			break;
		case 2:
			vypisZebricek();
			break;
		case 0:
			return 0;
		}
	}
}
