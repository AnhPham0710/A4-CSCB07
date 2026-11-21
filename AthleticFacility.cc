#include "AthleticFacility.h"
#include "util.h"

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

    if (getOwner() == player) {
        return "";
    }

    int rolls = diceRoll() + diceRoll();

    return "payment " + player + " " + getOwner() + " "
            + to_string(rolls * multipliers[getImprovementCount()]);
}