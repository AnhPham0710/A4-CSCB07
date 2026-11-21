#ifndef TUITION_H
#define TUITION_H

#include "Tile.h"

class Tuition: public Tile {
    const int tuitionAmount;
    const int tuitionPercent;
public:
    Tuition(int position, int tuitionAmount, int tuitionPercent);
    string onLandMessage(string player) override;
    string landed(string player) override;
};

#endif