#ifndef TILE_H
#define TILE_H
#include <string>

using namespace std;

class Tile {
    const int position;
    const string name;

public:
    Tile(int position, string name);
    virtual ~Tile() = default;
    int getPosition() const;
    string getName() const;
    // returns message to display when a player lands here
    virtual string onLandMessage(string player) = 0;
    // returns a command for what the tile does
    // e.g.
    // payment A B 300 -> A pays B $300,
    // move_to A 5 -> A moves to tile at position 5 (does not collect osap),
    // move A 5 -> A moves by 5 tiles (does collect osap),
    // tuition 100 20 -> a choice is offered: either pay $100 or 20% of total worth,
    // timscup A [...] -> A may have gotten a tims cup if available. Else, parse [...],
    // property A 300 -> A landed on an unowned property, and may either buy it for 300 or put it up for auction
    // athletic 4 5 10 A B -> A landed on athletic facility, rolled a 4 and 5, and must pay $9*10 to B.
    // (The following are returned by other functions),
    // mortgaged 300 IH -> Recipient may keep the property named IH mortgaged by paying $300 to BANK,
    virtual string landed(string player) = 0;
};

#endif