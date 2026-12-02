#ifndef CAMPUS_BUILDING_H
#define CAMPUS_BUILDING_H
#include <vector>
using namespace std;

#include "Property.h"

class CampusBuilding: public Property {
    const int monopolyThreshold;
    const string monopolyBlock;
    const int improvementCost;
    vector<int> rent;
public:
    // make sure the indices represent ownCount. (i.e. multipliers[0] should be 0)
    CampusBuilding(int position, int price,
                   string name, int monopolyThreshold,
                   string monopolyBlock,
                   int improvementCost,
                   vector<int> &rent,
                   string owner = "BANK",
                   int improvementCount = 0);
    string landed(string player) override;
    // assumes payment has not been completed yet,
    // returns a payment command
    // be sure to use try{} on this, it throw exceptions
    string updateImprovementCount(int newCount, bool loadingGame = false);
    int getImprovementCost() const;
    int getValue() const override;
    string getMonopolyBlock() const override;
};

#endif