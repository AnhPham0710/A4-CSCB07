#include "RaccoonRaid.h"

RaccoonRaid::RaccoonRaid(int position)
                        : Tile{position, "Raccoon Raid"} {}

string RaccoonRaid::onLandMessage(string player) {
    return "A group of racoon rummage through " + player + "'s backpack!";
}

string RaccoonRaid::landed(string player) {
    // may change if house rules in the future
    return "";
}