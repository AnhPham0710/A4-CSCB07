#include <iostream>
#include <stdexcept>
#include <string>
#include <algorithm>

#include "Player.h"
#include "CampusBuilding.h"

using namespace std;

Player::Player( const string & playerName,
                const char character,
                int timsCups,
                int money,
                vector<Property*> ownedProperties,
                int position,
                bool timsWaiting,
                int waitCount)
              : playerName{playerName},
                character{character},
                timsCups{timsCups},
                money{money},
                ownedProperties{ownedProperties},
                timsWaiting{timsWaiting},
                waitCount{waitCount},
                position{position} {}

string Player::getName() const {
    return playerName;
}

char Player::getChar() const {
    return character;
}

int Player::getMoney() const {
    return money;
}

int Player::getWorth() const {
    int worth = money;
    for (auto p : ownedProperties) {
        worth += p->getValue();
        if (p->getImprovementCount() > 0) {
            CampusBuilding *cb = static_cast<CampusBuilding*>(p);
            worth += cb->getImprovementCount() * cb->getImprovementCost();
        }
    }
    return worth;
}

int Player::getSaleValue() const {
    int worth = money;
    for (auto p : ownedProperties) {
        worth += p->getValue() - p->getPrice()/2;
        if (p->getImprovementCount() > 0) {
            CampusBuilding *cb = static_cast<CampusBuilding*>(p);
            worth += cb->getImprovementCount() * cb->getImprovementCost()/2;
        }
    }
    return worth;
}

int Player::getPosition() const {
   return position;
}

int Player::getTimsCup() const {
   return timsCups;
}

bool Player::getTimswaiting() const {
    return timsWaiting;
}

int Player::getWaitcount() const {
    return waitCount;
}

const vector<Property*> &Player::getProperties() const {
    return ownedProperties;
}

void Player::changeMoney(int money) {
    this->money += money;
}
void Player::giveMoney(int money, Player *receiver) {
    changeMoney(-money);
    receiver->changeMoney(money);
}

void Player::receiveProperty(Property *property) {
    ownedProperties.push_back(property);
    property->assignOwner(playerName);
}

void Player::loseProperty(Property *property) {
    auto location = find(ownedProperties.begin(), ownedProperties.end(), property);
    if (location == ownedProperties.end()) throw invalid_argument("Cannot lose a property that player does not own");
    ownedProperties.erase(location);
}

void Player::giveProperty(Property *property, Player *receiver) {
    loseProperty(property);
    // receiver won't receive something invalid if the above throws
    receiver->receiveProperty(property);
}

bool numCheck(const string & s) {
    bool check = true;
    for (char c : s) {
        if (!isdigit(c)) {
            check = false;
        }
    }
    return check;
}

Property* Player::findProperty(const string &s) {
    for (auto p : ownedProperties) {
        if (p->getName() == s) return p;
    }
    return nullptr;
}

void Player::trade(Player *other, const string &give, const string &receive) {
    // check if the given inputs are numbers
    bool giveCheck = numCheck(give);
    bool receiveCheck = numCheck(receive);
    // automatically reject if both are numbers (cannot trade money with money)
    if (giveCheck && receiveCheck) {
        return;
    }
    else if (giveCheck) {
        // check if the other player has the property
        try {
            other->giveProperty(findProperty(receive), this);
            giveMoney(stoi(give), other);
        } catch (invalid_argument &e) {
            // other did not have property
            return;
        }
    }
    else if (receiveCheck) {
        // check if this player has the property
        try {
            giveProperty(findProperty(give), other);
            other->giveMoney(stoi(receive), this);
        } catch (invalid_argument &e) {
            // this did not have property
            return;
        }
    }
    else {
        Property *recTile = findProperty(receive);
        Property *giveTile = findProperty(give);
        if (recTile != nullptr && giveTile != nullptr) {
            giveProperty(giveTile, other);
            other->giveProperty(recTile, this);
        }
    }
}
int Player::getState() {
    // return current position of the player
    return this -> position;
}
void Player::moveForward(const int distance) {
    // take position mod 40 since the size of the board is 40 tiles
    position = (((position + distance) % 40) + 40) % 40;
}
void Player::moveTo(int pos) {
    position = pos;
}
bool Player::useCup() {
    if (this->timsCups > 0) {
        --this->timsCups;
        return true;
    }
    return false;
}
void Player::gainCup() {
    ++timsCups;
}
void Player::updateTimsStatus(bool waiting) {
    // update timsWaiting when entering/leaving the Tims line
    this -> timsWaiting = waiting;
    // when entering, set timer to 3
    if (waiting) {
        this -> waitCount = 3;
    }
}

void Player::mortgage(const string &sproperty){
    try {
            Property *p = findProperty(sproperty);
            p->mortgage();
        } catch (invalid_argument &e) {

            return;
        }
}

void Player::unmortgage(const string &sproperty){
    try {
            Property *p = findProperty(sproperty);
            p->unmortgage();
        } catch (invalid_argument &e) {

            return;
        }
}

// “playerName, money: <amount>, properties: <property 1>, <property 2>, … ”
ostream & operator<<(ostream & out, const Player &p) {
    out << p.getName() << ", money: " << p.getMoney() << ", properties: ";
    for (auto prop : p.getProperties()) {
        out << prop->getName() << ", ";
    }
    out << endl;
    out << "Total worth: " << p.getWorth() << endl;
    return out;
}