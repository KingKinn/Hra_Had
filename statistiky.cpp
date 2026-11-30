#include "statistiky.h"
#include "hra.h"

#include<stdlib.h>
#include <stdio.h>
#include <string.h>
#include <Windows.h>


void setTime(struct Statistiky* s, time_t zacatek, time_t konec) {
    int celkem_sekund = (int)difftime(konec, zacatek);

    s->minuty = celkem_sekund / 60;
    s->sekundy = celkem_sekund % 60;
}

// nastavi uroven hry na zaklade snedeneho ovoce
// cim vyssi level, tim vetsi skore
// cim vyssi level, tim vice ovoce potreba na level up
void setUroven(struct Statistiky* s, int pocetSnedenehoOvoce, int celkoveMaxOvoce) {
    if (s == NULL) return;

    // Ošetøení maxima
    if (pocetSnedenehoOvoce > celkoveMaxOvoce) {
        pocetSnedenehoOvoce = celkoveMaxOvoce;
    }

    celkoveMaxOvoce /= 2; // Polovina pro zrychleni prubehu levelovani

    int procento = (pocetSnedenehoOvoce * 100) / celkoveMaxOvoce;

    if (procento < 5) {
        s->uroven = 1;
        system("color 0f");
    }
    else if (procento < 10) {
        s->uroven = 2;
        system("color 03");
    }
    else if (procento < 20) {
        s->uroven = 3;
        system("color 06");
    }
    else if (procento < 50) {
        s->uroven = 4;
        system("color 0d");
    }
    else {
        system("color f0");
        s->uroven = 5;

    }
}

void updateStatistiky(struct Hra* hra) {
    if (hra == NULL) return;
    setTime(&hra->s, hra->zacatek, hra->konec);
	setUroven(&hra->s, hra->h.dlzka - 3, hra->n.width * hra->n.height - 3);
}

void ulozStatistiky(struct Statistiky s) {


    printf("\n     Zadaj meno hraca: ");

    int znak;
    //vycistenie vstupu
    while ((znak = getchar()) != '\n' && znak != EOF) {}

    //zadanie mena
    if (fgets(s.meno, sizeof(s.meno), stdin) == NULL) {
        return;
    }
    //Odstranenie noveho riadka z mena
    s.meno[strcspn(s.meno, "\r\n")] = '\0';

    //Ak nema meno
    if (s.meno[0] == '\0') {
        strcpy(s.meno, "Neznamy");
    }


    struct Statistiky hraci[11];
    int pocet = 0;

    // Nacitanie existujucich hracov
    FILE* subor = fopen("zebricek.txt", "r");

    if (subor == NULL) {
        return;
    }

    //nacita max 10 existujucich hracov, top 10
    while (pocet < 10) {

        int vysledok = fscanf(subor, "%s %d %02d:%02d %d", hraci[pocet].meno, &hraci[pocet].skore, &hraci[pocet].minuty, &hraci[pocet].sekundy, &hraci[pocet].uroven);

        //kontorla nacitania poctu udajov
        if (vysledok != 5) {
            break;
        }

        pocet++;
    }

        fclose(subor);


    // Kontrola, ci sa novy hrac dostane do TOP 10
    if (pocet == 10 && s.skore <= hraci[9].skore) {
        return;
    }

    // Pridanie noveho hraca na koniec pola
    hraci[pocet] = s;
    pocet++;

    // Zoradenie podla skore
    for (int i = 0; i < pocet - 1; i++) {

        for (int j = i + 1; j < pocet; j++) {
            if (hraci[i].skore < hraci[j].skore) {

                struct Statistiky pomocna = hraci[i];
                hraci[i] = hraci[j];
                hraci[j] = pomocna;
            }
        }
    }


    subor = fopen("zebricek.txt", "w");

    if (subor == NULL) {
        return;
    }

    if (pocet > 10) {
        pocet = 10;
    }

    // Zapisanie TOP 10 do suboru
    for (int i = 0; i < pocet; i++) {

        fprintf(subor, "%s %d %02d:%02d %d\n", hraci[i].meno, hraci[i].skore, hraci[i].minuty, hraci[i].sekundy, hraci[i].uroven);

    }

    fclose(subor);

}


void vypisZebricek(){

    FILE* subor = fopen("zebricek.txt", "r");


    //pomocna struct na nacitanie
    struct Statistiky s;
    int pocet = 0;

    printf("\n===== ZEBRICEK HRACOV =====\n");

    while (pocet < 10) {

        //nacitanie udajov
        int vysledok = fscanf(subor, "%s %d %02d:%02d %d", s.meno, &s.skore, &s.minuty, &s.sekundy, &s.uroven);

        if (vysledok != 5) {
            break;
        }

        //vypis: poradie, meno, skore, cas, uroven
        printf("%d. %s | Skore: %d | Cas: %02d:%02d | Uroven: %d\n", pocet + 1, s.meno, s.skore, s.minuty, s.sekundy, s.uroven);

        pocet++;
    }

    fclose(subor);

    //zobrazenie na 5 sekund
    Sleep(5000);
}