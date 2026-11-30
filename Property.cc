#include "Property.h"
#include "util.h"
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
    if (improvementCount == -1) return "mortgaged " + to_string(price * UNMORTGAGE_TAX);
    return "";
}

string Property::mortgage() {
    if (improvementCount > 0) throw logic_error("cannot mortgage property with improvements");
    improvementCount = -1;
    return "payment Bank " + owner + " " + to_string(price*MORTGAGE_RATE);
}

string Property::unmortgage() {
    improvementCount = 0;
    int cost = price * (MORTGAGE_RATE + UNMORTGAGE_TAX);
    return "payment " + owner + " Bank " + to_string(cost);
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
    return improvementCount >= 0? price : price/2;
}

int Property::getPrice() const {
    return price;
}

void Property::updateOwnCount(int newCount) {
    playerOwnCount = newCount;
}

string Property::onLandMessage(string player) {
    string message = player + " landed on ";
    if (owner == "Bank") {
        message += "an unowned ";
    } else if (owner == player) {
        message += "their own ";
    } else {
        message += owner + "'s ";
    }
    message += getName() + ".";
    return message;
}

string Property::landed(string player) {
    if (owner == "Bank") return "property " + player + " " + to_string(price);
    return "";
}