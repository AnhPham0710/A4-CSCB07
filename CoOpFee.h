#ifndef CO_OP_FEE_H
#define CO_OP_FEE_H

#include "Tile.h"

class CoOpFee: public Tile {
    const int fee;
public:
    CoOpFee(int position, int fee);
    string onLandMessage(string player) override;
    string landed(string player) override;
};

#endif