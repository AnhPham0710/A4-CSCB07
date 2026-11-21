#ifndef ARTS_ADMIN_H
#define ARTS_ADMIN_H
#include <vector>
using namespace std;

#include "Tile.h"

class ArtsAdmin: public Tile {
    vector<int> money;
    vector<double> probabilities;
public:
    ArtsAdmin(int position, vector<int> &money, vector<double> &probabilities);
    string onLandMessage(string player) override;
    // also returns a coffee cup with 1% chance. Ignore if at 4 cups.
    string landed(string player) override;
};

#endif