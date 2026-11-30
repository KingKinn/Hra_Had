#pragma once

#include "suradnice.h"

struct Nastavenia {
    int obtiaznost[5];
    int inkrement;
    int base_inkrement;
    int width;
    int height;
    int interval;
    struct Suradnice offset;
};