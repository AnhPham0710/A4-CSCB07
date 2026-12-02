#include "AthleticFacility.h"
#include "util.h"
#include <string>

AthleticFacility::AthleticFacility(int position, int price,
                                   string name,
                                   vector<int> &multipliers,
                                   string owner,
                                   int improvementCount)
                                  : Property{position, name, price, owner, improvementCount}
                                  , multipliers{multipliers} {}

string AthleticFacility::landed(string player) {
    string message = Property::landed(player);
    if (message != "") return message;

    int roll1 = diceRoll();
    int roll2 = diceRoll();

    string msg = "athletic ";
    msg += to_string(roll1) + " " + to_string(roll2) + " ";
    msg += to_string(multipliers[getPlayerOwnCount()]) + " ";
    msg += player + " " + getOwner();
    return msg;
}

string AthleticFacility::getMonopolyBlock() const {
    return "AthleticFacility";
}