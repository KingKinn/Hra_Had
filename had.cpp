#include "had.h"
#include <stdlib.h>

//vytvlrenie hada na zaciatku hry v strede
struct Had vytvorHada(struct Nastavenia n){

    //vynulovaniecelej struktury
    struct Had h = {0};

    //default hlava + 2x telo
    h.dlzka = 3;

    //smer hlavy
    h.smer = vpravo;

    //prvotni alokace velikosti tela
    int maxPolicek = n.width * n.height;
    h.telo = (struct Suradnice*) malloc(maxPolicek * sizeof(struct Suradnice)); // musime na konci hry uvolnit

    if (h.telo == NULL) return { NULL };


    //nastavenie suradnic, hlavy a tela
    for (int i = 0; i < h.dlzka; i++)
    {
        h.telo[i].x = n.offset.x + n.width / 2 - i;
        h.telo[i].y = n.offset.y + n.height / 2;
    }

    return h;
}

//posunutie hada o jednu poziciu, ideme od zadu smerom ku hlave
//vzdy posledny na predposledny potom predposledny na ten pred tym az ku hlave
void posunHada(struct Had *h)
{
    for (int i = h->dlzka - 1; i > 0; i--)
    {
        h->telo[i] = h->telo[i - 1];
    }

    //zmena smeru hlavy
    switch (h->smer)
    {
        case hore:
            h->telo[0].y--;
            break;

        case dole:
            h->telo[0].y++;
            break;

        case vlavo:
            h->telo[0].x--;
            break;

        case vpravo:
            h->telo[0].x++;
            break;
    }
}

//predlzenie po zjedeni jablka
void predlzenieHada(struct Had *h, struct Suradnice chvost){
    h->telo[h->dlzka] = chvost;
    h->dlzka++;
}

//riesenie kolizie hada
int koliziaTela(struct Had h){
    //od 4 lebo had nemoze narazit do hlavy a prvych 3

    for (int i = 4; i < h.dlzka; i++){
        //porovnanie suradnic hlavy s telom od 5. casti
        if (h.telo[0].x == h.telo[i].x && h.telo[0].y == h.telo[i].y){
            return 1;
        }
    }

    return 0;
}