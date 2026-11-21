#ifndef GO_TO_TIMS_H
#define GO_TO_TIMS_H

#include "Tile.h"

class GoToTims: public Tile {
    const int timsPosition;
public:
    GoToTims(int position, int timsPosition);
    string onLandMessage(string player) override;
    string landed(string player) override;
};

#endif