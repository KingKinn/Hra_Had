#include <stdlib.h>
#include <stdio.h>
#include <Windows.h>
#include "plocha.h"

void posunKurzor(Suradnice bod) {
	COORD souradnice;
	souradnice.X = bod.x;
	souradnice.Y = bod.y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), souradnice);
}

void pisZnak(Suradnice bod, char znak) {
	posunKurzor(bod);
	printf("%c", znak);
}

void setInterval(struct Nastavenia* n, int level) {
	if (level > 5) level = 5;
	n->interval = n->obtiaznost[level - 1];
}

void setInkrement(struct Nastavenia* n, time_t zacatek, time_t konec, int uroven) {
	time_t aktualni_cas = time(nullptr);
	double uplynuly_cas_sekund = difftime(konec, zacatek);

	// kazdych deset sekund klesne inkrement o 1, ale nikdy nesmi klesnout pod 1
	// zaroven kazdou urovni se zvyssi body za ovoce
	int inkrement = (n->base_inkrement - (int)(uplynuly_cas_sekund / 10.0) * 5) * uroven * 10;

	if (inkrement < 1) {
		inkrement = 1;
	}
	n->inkrement = inkrement;
}

struct Nastavenia vytvorNastavenia() {
	struct Nastavenia n;
	// otevreni souboru
	FILE* soubor;
	soubor = fopen("nastavenia.txt", "r");
	
	// check pro chybu otevreni
	if (soubor == NULL) {
		printf("Soubor se nepodarilo otevrit!\n");
		return {NULL};
	}

	// naèítáme hodnoty ze souboru
	// fgets cte radek po radku a sscanf parsuje hodnoty a vraci kolik promennych se podarilo nacist
	char radek[250];
	while (fgets(radek, sizeof(radek), soubor)) {
		if (radek[0] == '\n' || radek[0] == '\r') continue;
		if (sscanf(radek, "width=%d", &n.width) == 1) continue;
		if (sscanf(radek, "height=%d", &n.height) == 1) continue;
		if (sscanf(radek, "base_inkrement=%d", &n.base_inkrement) == 1) continue;
		if (sscanf(radek, "offset=%d,%d", &n.offset.x, &n.offset.y) == 2) continue;
		if (sscanf(radek, "obtiaznost=%d,%d,%d,%d,%d",
			&n.obtiaznost[0],
			&n.obtiaznost[1],
			&n.obtiaznost[2],
			&n.obtiaznost[3],
			&n.obtiaznost[4]) == 5) continue;

	}
	// zavreni souboru
	fclose(soubor);
	setInterval(&n, 1); // nastaveni defaultni obtiaznosti na 1
	setInkrement(&n, 0, 0, 1); // nastaveni defaultniho inkrementu

    return n;
}

void updateNastavenia(struct Hra* hra) {
	setInterval(&hra->n, hra->s.uroven);
	setInkrement(&hra->n, hra->zacatek, hra->konec, hra->s.uroven);
}

void inicializujObrazovku(struct Nastavenia n) {
	enum characters {
		horizontal = 205,
		horizontal_middleup = 202,
		horizontal_middledown = 203,
		vertical = 186,
		vertical_middleleft = 185,
		vertical_middleright = 204,
		corner_leftup = 201,
		corner_leftdown = 200,
		corner_rightup = 187,
		corner_rightdown = 188,
	};

	system("cls");
	// bez toho aniž bych spáchal nìjaký zloèiny to nevycentruju, soráè
	// horizontalni ohraniceni
	for (int i = 0; i < n.width+2; i++) {
		pisZnak({ i, 0 }, horizontal);
		pisZnak({ i, 3 }, horizontal);
		pisZnak({ i, n.height + n.offset.y }, horizontal);
	}

	// vertikalni ohraniceni
	for (int i = 0; i < n.height + 5; i++) {
		pisZnak({ 0,i }, vertical);
		pisZnak({ 1 + n.width ,i }, vertical);
	}

	// rohy
	pisZnak({ 0, 0 }, corner_leftup);
	pisZnak({ n.width + 1, 0 }, corner_rightup);
	pisZnak({ 0, n.height + 4 }, corner_leftdown);
	pisZnak({ n.width + 1, n.height + 4 }, corner_rightdown);

	// ramecky
	// ramecek lvl
	pisZnak({ n.offset.x + 3, 0 }, horizontal_middledown);
	pisZnak({ n.offset.x + 3, 1 }, vertical);
	pisZnak({ n.offset.x + 3, 2 }, vertical);
	pisZnak({ n.offset.x + 3, n.offset.y - 1 }, horizontal_middleup);

	// ramecek cas
	pisZnak({ n.width - 5, 0 }, horizontal_middledown);
	pisZnak({ n.width - 5, 1 }, vertical);
	pisZnak({ n.width - 5, 2 }, vertical);
	pisZnak({ n.width - 5, n.offset.y - 1 }, horizontal_middleup);
}


void pisHad(struct Had h) {
	char hlava = 254, telo = 177;
	pisZnak(h.telo[0], hlava);
	for(int i = 1; i < h.dlzka; i++) pisZnak(h.telo[i], telo);
}

void mazChvost(struct Suradnice chvost) {
	pisZnak(chvost, ' ');
}

void pisOvoce(struct Suradnice jablko) {
	char ovoce = 248;
	pisZnak(jablko, ovoce);
}

void pisStatistiky(struct Statistiky s, int width) {
	//LVL
	posunKurzor({ 1,1 });
	printf("LVL");
	posunKurzor({ 2,2 });
	printf("%d", s.uroven);

	//CAS
	// " CAS #"
	// "00:00#"
	posunKurzor({width - 3, 1});
	printf("CAS");
	posunKurzor({ width - 4, 2 });
	printf("%02d:%02d", s.minuty, s.sekundy);

	// skore
	//"  SKORE  "
	//"000000000"
	posunKurzor({ width / 2 - 2, 1 });
	printf("SKORE");
	posunKurzor({ (width / 2 - 4), 2 });
	printf("%09d", s.skore);
}

void pisKonec(char* hlaseni, bool prohra, struct Nastavenia n) {
	int center = n.width / 2;
	posunKurzor({ n.width / 2 - (int)strlen(hlaseni) / 2, n.height / 2 + n.offset.y });
	printf("%s", hlaseni);
	posunKurzor({ n.width / 2 - (int)strlen("Zmackni ENTER") / 2, n.height / 2 + n.offset.y + 2});
	printf("Zmacni ENTER");

}

void mazPole(struct Nastavenia n) {
		for (int i = 0; i < n.height; i++) {
			for (int j = 0; j < n.width; j++) {
				pisZnak({ j + n.offset.x, i + n.offset.y }, ' ');
			}
		}
}