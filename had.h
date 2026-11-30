#pragma once

#include "nastavenia.h"
#include "suradnice.h"

enum Smer {
    hore,
    dole,
    vlavo,
    vpravo
};

struct Had {
    //ukazatel na telo, ktere se dynamicky alokuje
    struct Suradnice* telo;

    //aktualny smer, dlzka
    int dlzka;
    enum Smer smer;
};

struct Had vytvorHada(struct Nastavenia n);

void posunHada(struct Had* h);

void predlzenieHada(struct Had* h, struct Suradnice chvost);

int koliziaTela(struct Had h);