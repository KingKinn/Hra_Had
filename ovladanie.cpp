
#include "ovladanie.h"

#include <conio.h>

//void zmackniSpace() {
//    int klaves;
//    do {
//        klaves = _getch();
//    }
//    while (klaves != 32);
//}

//nacitanie klaves
void nacitajKlaves(struct Had *h)
{

    //ulozenie povodneho smeru, kvoli 180stupnovemu meneniu smeru, teda zakazany smer opaacny
    enum Smer povodnySmer = h->smer;

    //spracovanie aktualne stlacenych klaves
    while (_kbhit())
    {
        int klaves = _getch();
/*
 * 2. Špeciálny kláves
            Šípky sa pomocou _getch() načítavajú na dvakrát.

            Prvé zavolanie vráti hodnotu 224 alebo 0, čím nám oznámi, že ide o špeciálny kláves.

            Druhé zavolanie vráti kód konkrétneho klávesu.
            Kláves	        Prvé _getch()	    Druhé _getch()
            ↑ Hore	    224  alebo 0	            72
            ↓ Dole	    224  alebo 0	            80
            ← Vľavo	    224  alebo 0	            75
            → Vpravo	224  alebo 0	            77
 */
        //kontrola specialneho klavesu
        if (klaves == 224 || klaves == 0)
        {
            //nacitanie konkretnej sipky
            klaves = _getch();

            //zmena smeru so zakazom na opacny
            switch (klaves)
            {
                case 72:
                    if (povodnySmer != dole)
                        h->smer = hore;
                    break;

                case 80:
                    if (povodnySmer != hore)
                        h->smer = dole;
                    break;

                case 75:
                    if (povodnySmer != vpravo)
                        h->smer = vlavo;
                    break;

                case 77:
                    if (povodnySmer != vlavo)
                        h->smer = vpravo;
                    break;
            }
        }
    }
}

