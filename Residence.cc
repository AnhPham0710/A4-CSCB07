#include "Residence.h"

Residence::Residence(int position, int price,
                     string name,
                     vector<int> &costs,
                     string owner,
                     int improvementCount)
                    : Property{position, name, price, owner, improvementCount}
                    , costs{costs} {}

string Residence::landed(string player) {
    string message = Property::landed(player);
    if (message != "") return message;

    if (getOwner() == player) {
        return "";
    }

    return "payment " + player + " " + getOwner() + " "
            + to_string(costs[getImprovementCount()]);
}