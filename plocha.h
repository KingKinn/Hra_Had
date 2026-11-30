// hlavicka pro praci s plochou/obrazovkou
#pragma once

#include <time.h>

#include "hra.h"
#include "had.h"
#include "nastavenia.h"
#include "statistiky.h"
#include "suradnice.h"

struct Hra;

struct Nastavenia vytvorNastavenia();

void updateNastavenia(struct Hra* hra);
void setInterval(struct Nastavenia* n, int level);
void setInkrement(
    struct Nastavenia* n,
    time_t zacatek,
    time_t konec,
    int uroven
);

void inicializujObrazovku(struct Nastavenia n);
void pisHad(struct Had h);
void mazChvost(struct Suradnice chvost);
void pisOvoce(struct Suradnice jablko);
void pisStatistiky(struct Statistiky s, int width);
void mazPole(struct Nastavenia n);
void pisKonec(char* hlaseni, bool prohra, struct Nastavenia n);

void posunKurzor(struct Suradnice bod);
void pisZnak(struct Suradnice bod, char znak);