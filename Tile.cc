#include "Tile.h"

Tile::Tile(int position, string name)
          : position{position}, name{name} {}

int Tile::getPosition() const {
    return position;
}

string Tile::getName() const {
    return name;
}