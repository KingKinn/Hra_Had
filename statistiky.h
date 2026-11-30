#pragma once

#include <time.h>

struct Hra;

struct Statistiky {
    char meno[50];
    int minuty;
    int sekundy;
    int skore;
    int uroven;
};

void setTime(struct Statistiky* s, time_t zacatek, time_t konec);

void setUroven(struct Statistiky* s, int pocetSnedenehoOvoce, int celkoveMaxOvoce);

void updateStatistiky(struct Hra* hra);

void ulozStatistiky(struct Statistiky s);

void vypisZebricek();