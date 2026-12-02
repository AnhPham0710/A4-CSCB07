#include "Property.h"
#include "config.h"
#include <stdexcept>

void Property::setImprovementCount(int newCount) {
    improvementCount = newCount;
}

Property::Property(int position, string name,
                   int price, string owner,
                   int improvementCount)
                  : Tile{position, name}
                  , owner{owner}
                  , price{price}
                  , improvementCount{improvementCount}
                  , playerOwnCount{0} {}

Property::~Property() {}

string Property::assignOwner(string player) {
    if (player == owner) throw invalid_argument("cannot transfer property to self");
    if (improvementCount > 0) throw logic_error("cannot transfer property with improvements");
    owner = player;
    notifyObservers();
    if (improvementCount == -1) return "mortgaged " + to_string((int)(price * UNMORTGAGE_TAX)) + " " + getName();
    return "";
}

string Property::mortgage() {
    if (improvementCount > 0) throw logic_error("cannot mortgage property with improvements");
    improvementCount = -1;
    return "payment BANK " + owner + " " + to_string(price*MORTGAGE_RATE);
}

string Property::unmortgage() {
    improvementCount = 0;
    int cost = price * (MORTGAGE_RATE + UNMORTGAGE_TAX);
    return "payment " + owner + " BANK " + to_string(cost);
}

string Property::getOwner() const {
    return owner;
}

int Property::getImprovementCount() const {
    return improvementCount;
}

int Property::getPlayerOwnCount() const {
    return playerOwnCount;
}

int Property::getValue() const {
    return improvementCount >= 0? price : price*MORTGAGE_RATE;
}

int Property::getPrice() const {
    return price;
}

void Property::updateOwnCount(int newCount) {
    playerOwnCount = newCount;
}

string Property::onLandMessage(string player) {
    string message = player + " landed on ";
    if (owner == "BANK") {
        message += "an unowned ";
    } else if (owner == player) {
        message += "their own ";
    } else {
        message += owner + "'s ";
    }
    message += getName() + ". ";
    if (improvementCount == -1 && owner != player) {
        message += "It was mortgaged, so nothing happened.";
    }
    return message;
}

string Property::landed(string player) {
    if (owner == "BANK") return "property " + player + " " + to_string(price);
    if (getOwner() == player || improvementCount == -1) {
        return "nothing happens"; // won't get parsed
    }
    return "";
}