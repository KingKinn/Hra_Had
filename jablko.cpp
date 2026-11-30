#include "jablko.h"

#include <stdlib.h>

//nahodne generovana pozicia jablka
struct Suradnice vytvorJablko(struct Had h, struct Nastavenia n){

    struct Suradnice jablko;
    int kolizia;

    do
    {
        kolizia = 0;
    //nahodne generovanie mimo stien
		jablko.x = rand() % (n.width - 1 + 1) + n.offset.x;
        jablko.y = rand() % (n.height - 1 + 1) + n.offset.y;

        for (int i = 0; i < h.dlzka; i++)
        {
            //bez kolizie s hadom
            if (jablko.x == h.telo[i].x && jablko.y == h.telo[i].y)
            {
                kolizia = 1;
                break;
            }
        }

        //ak nastala opakujeme generovanie
    } while (kolizia == 1);

    //vratenie suradnic
    return jablko;
}
