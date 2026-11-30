
#include <stdlib.h>
#include <stdio.h>
#include <Windows.h>
#include "hra.h"

bool jeStena(struct Suradnice bod, struct Nastavenia n) {
    // kontrolujeme, zdali je bod mimo hraci pole
    return ((bod.x < n.offset.x || bod.x > n.width - 1 + n.offset.x) || (bod.y < n.offset.y || bod.y > n.height - 1 + n.offset.y)) ? true : false;
}

bool jeOvoce(struct Suradnice bod, struct Suradnice ovoce) {
    // kontrolujeme, zdali je bod na pozici ovoce
    return (bod.x == ovoce.x && bod.y == ovoce.y) ? true : false;
}

bool checkVyhra(struct Hra hra) {
    // kontrolujeme, zdali had dosahl maximalni delky
    return (hra.h.dlzka == (hra.n.width * hra.n.height)) ? true : false;
}

void inicializaceHry(struct Hra* hra)
{
    if (hra == nullptr)
    {
        return;
    }

    // Vynulování celé struktury hry.
    *hra = {};

    hra->n = vytvorNastavenia();

    // Zaèátek hry; konec zatím není znám.
    hra->zacatek = time(nullptr);
    hra->konec = time(nullptr);

    // Výchozí hodnoty statistik.
    hra->s.minuty = 0;
    hra->s.sekundy = 0;
    hra->s.skore = 0;
    hra->s.uroven = 1;

    // Inicializace generátoru náhodných èísel.
    srand(GetTickCount64());

    // Vytvoøení hada a prvního jablka.
    hra->h = vytvorHada(hra->n);
    hra->jablko = vytvorJablko(hra->h, hra->n);

    hra->gameover = false;
    strcpy(hra->hlaseni, "");
}

void play()
{
    struct Hra hra;
    system("color 07");

    inicializaceHry(&hra);
    inicializujObrazovku(hra.n);

    // gameloop
    while (!hra.gameover) {
        nacitajKlaves(&hra.h);

        struct Suradnice chvost = hra.h.telo[hra.h.dlzka - 1]; // po posunu ztratime ocas, napred ho ulozime do pameti
        posunHada(&hra.h);

        // check kolize hlavy oproti stenam
        if (jeStena(hra.h.telo[0], hra.n)) {
            hra.gameover = true;
            strcpy(hra.hlaseni, "Narazil jsi do steny!");
            break;
        }
        // naraz do tela
        if (koliziaTela(hra.h)) {
            strcpy(hra.hlaseni, "Narazil jsi do sveho tela!");
            hra.gameover = true;
            break;
        }
        
        // naraz do ovoce
        if (jeOvoce(hra.h.telo[0], hra.jablko)) {
            predlzenieHada(&hra.h, chvost);

            hra.s.skore += hra.n.inkrement; // pricitame skore podle nastaveni

            if (checkVyhra(hra)) { // kontrolujeme vyhru pred generovanim noveho ovoce
                updateStatistiky(&hra);
                strcpy(hra.hlaseni, "Vyhral jsi!");
                break;
            }

            hra.jablko = vytvorJablko(hra.h, hra.n);
        }
        else mazChvost(chvost);

        hra.konec = time(nullptr); // Aktualizace casovace pro konec
        updateStatistiky(&hra);
        updateNastavenia(&hra); // Update rychlosti, urovne, ...

        // Vypis game state
        pisStatistiky(hra.s, hra.n.width);
        pisHad(hra.h);
        pisOvoce(hra.jablko);
        fflush(stdout);
		posunKurzor({ 0, 0 });

        Sleep(hra.n.interval); // Prodleva mezi pohyby hada
    }

    konec(&hra);
}

void konec(struct Hra* hra) {
    free(hra->h.telo); // Uvolnìní pamìti pro tìlo hada
    mazPole(hra->n);
    pisKonec(hra->hlaseni, hra->gameover, hra->n);
    if (hra->gameover) system("color 4f");
    else system("color 2f");

    //posunutie kurzora pod hracie pole
    posunKurzor({0, hra->n.height + hra->n.offset.y + 1});

    //ulozenie statistik
    ulozStatistiky(hra->s);

    //zmackniSpace();
}