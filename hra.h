#pragma once

#include <time.h>

#include "had.h"
#include "jablko.h"
#include "nastavenia.h"
#include "ovladanie.h"
#include "plocha.h"
#include "statistiky.h"
#include "suradnice.h"

struct Hra {
    time_t zacatek;
    time_t konec;
    struct Nastavenia n;
    struct Statistiky s;
    struct Had h;
    struct Suradnice jablko;
    bool gameover;
    char hlaseni[30]; // Pouzije se pro vypis konce hry, popøípadì chyby
};

void play();
void inicializaceHry(struct Hra* hra);
bool jeStena(struct Suradnice bod, struct Nastavenia n);
bool jeOvoce(struct Suradnice bod, struct Suradnice ovoce);
bool checkVyhra(struct Hra hra);
void konec(struct Hra* hra);