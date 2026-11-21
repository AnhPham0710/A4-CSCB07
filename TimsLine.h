#ifndef TIMS_LINE_H
#define TIMS_LINE_H

#include "Tile.h"

class TimsLine: public Tile {
    const int coffeeCost;
public:
    TimsLine(int position, int cost);
    string onLandMessage(string player) override;
    string landed(string player) override;
    int getCoffeeCost();
};

#endif