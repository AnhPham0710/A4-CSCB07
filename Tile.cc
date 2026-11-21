#include "Tile.h"

Tile::Tile(int position, string name)
          : position{position}, name{name} {}

int Tile::getPosition() {
    return position;
}

string Tile::getName() {
    return name;
}