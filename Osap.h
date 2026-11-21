#ifndef OSAP_H
#define OSAP_H

#include "Tile.h"

class Osap: public Tile {
    const int osapGrant;
public:
    Osap(int position, int grant);
    string onLandMessage(string player) override;
    string landed(string player) override;
    int getGrant();
};

#endif