#ifndef RESIDENCE_H
#define RESIDENCE_H
#include <vector>
using namespace std;

#include "Property.h"

class Residence: public Property {
    vector<int> costs;
public:
    // make sure the indices represent ownCount. (i.e. costs[0] should be 0)
    Residence(int position, int price,
              string name,
              vector<int> &costs,
              string owner = "BANK",
              int improvementCount = 0);
    string landed(string player) override;
    string getMonopolyBlock() const override;
};

#endif