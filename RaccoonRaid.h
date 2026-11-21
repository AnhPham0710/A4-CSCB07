#ifndef RACOON_RAID_H
#define RACOON_RAID_H

#include "Tile.h"

class RaccoonRaid: public Tile {
public:
    RaccoonRaid(int position);
    string onLandMessage(string player) override;
    string landed(string player) override;
};

#endif