#ifndef ATHLETIC_FACILITY_H
#define ATHLETIC_FACILITY_H
#include <vector>
using namespace std;

#include "Property.h"

class AthleticFacility: public Property {
    vector<int> multipliers;
public:
    // make sure the indices represent ownCount. (i.e. multipliers[0] should be 0)
    AthleticFacility(int position, int price,
                     string name,
                     vector<int> &multipliers,
                     string owner = "BANK",
                     int improvementCount = 0);
    string landed(string player) override;
    string getMonopolyBlock() const override;
};

#endif