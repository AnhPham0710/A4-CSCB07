#ifndef TILE_H
#define TILE_H
#include <string>

using namespace std;

class Tile {
    const int position;
    const string name;

public:
    Tile(int position, string name);
    int getPosition();
    string getName();
    // returns message to display when a player lands here
    virtual string onLandMessage(string player) = 0;
    // returns a command for what the tile does
    // e.g.
    // payment A B 300 -> A pays B $300
    // move_to A 5 -> A moves to tile at position 5 (does not collect osap)
    // move A 5 -> A moves by 5 tiles (does collect osap)
    // tuition 100 20 -> a choice is offered: either pay $100 or 20% of total worth
    // timscup A [...] -> A may have gotten a tims cup if available. Else, parse [...]
    virtual string landed(string player) = 0;
};

#endif