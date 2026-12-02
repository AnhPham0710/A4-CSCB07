#include "CampusBuilding.h"
#include "config.h"
#include <stdexcept>

CampusBuilding::CampusBuilding(int position, int price,
                               string name, int monopolyThreshold,
                               string monopolyBlock,
                               int improvementCost,
                               vector<int> &rent,
                               string owner,
                               int improvementCount)
                              : Property{position, name, price, owner, improvementCount}
                              , monopolyThreshold{monopolyThreshold}
                              , monopolyBlock{monopolyBlock}
                              , improvementCost{improvementCost}
                              , rent{rent} {}

string CampusBuilding::landed(string player) {
    string message = Property::landed(player);
    if (message != "") return message;

    int improvs = getImprovementCount();
    bool monopoly = getPlayerOwnCount() == monopolyThreshold;
    int cost = rent[improvs];
    if (improvs == 0 && monopoly) cost *= 2;

    return "payment " + player + " " + getOwner() + " " + to_string(cost);
}

string CampusBuilding::updateImprovementCount(int newCount, bool loadingGame) {
    if (newCount > 5) throw invalid_argument("cannot add improvements beyond 5");
    if (newCount < 0) throw invalid_argument("cannot remove improvements below 0");
    if (getPlayerOwnCount() != monopolyThreshold && !loadingGame)
        throw runtime_error("cannot update improvements without a monopoly.");

    int diff = newCount - getImprovementCount();
    int cost = diff * improvementCost;
    setImprovementCount(newCount);
    if (cost < 0) {
        return "payment BANK " + getOwner() + " " + to_string(-cost * IMPROVEMENT_SALE_RATE);
    }
    return "payment " + getOwner() + " BANK " + to_string(cost);
}

int CampusBuilding::getImprovementCost() const {
    return improvementCost;
}

int CampusBuilding::getValue() const {
    int value = Property::getValue();
    if (getImprovementCount() > 0) {
        value += getImprovementCount() * improvementCost;
    }
    return value;
}

string CampusBuilding::getMonopolyBlock() const {
    return monopolyBlock;
}