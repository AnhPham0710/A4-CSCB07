#include "TimsLine.h"

TimsLine::TimsLine(int position, int cost)
          : Tile{position, "Tim's Line"}, coffeeCost{cost} {}

string TimsLine::onLandMessage(string player) {
    return player + " arrives at Tim's, but isn't thirsty.";
}

string TimsLine::landed(string player) {
    return "";
}

int TimsLine::getCoffeeCost() {
    return coffeeCost;
}