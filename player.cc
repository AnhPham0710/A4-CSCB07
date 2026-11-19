#include <iostream>
#include <string>

#include "player.h"

using namespace std;

Player::Player( const string & playerName, const char character, int timsCups, int money, PropertyNode *ownedProperties, bool timsWaiting, int waitCount, int worth, int position ) : playerName{playerName}, character{character}, timsCups{0}, money{0}, ownedProperties{nullptr}, timsWaiting{false}, waitCount{0}, worth{0}, position{0} {} 
Player::~Player() {
    // delete assigned propeties
    PropertyNode *cur = this -> ownedProperties;
    while (cur != nullptr) {
        PropertyNode *tmp = cur -> next;
        delete cur;
        cur = tmp;
    }
}

string Player::getName() {
    return this -> playerName;
}

int Player::getMoney() {
    return this -> money;
}

PropertyNode* Player::getPropertyNode() {
    return this -> ownedProperties;
}

void Player::changeMoney(int money) {
    this -> money += money;
}
void Player::giveMoney(int money, Player *receiver) {
    this -> changeMoney(-money);
    receiver -> changeMoney(money);
}

void Player::receiveProperty(Tile *property) {
    PropertyNode *cur = this -> ownedProperties;
    // case 1 no property
    if (cur == nullptr) {
        cur = new PropertyNode{property, nullptr};
        return;
    }
    // case 2 pre-existing properties
    while(cur -> next != nullptr) {
        cur = cur -> next;
    }
    cur -> next = new PropertyNode{property, nullptr};
}

void Player::loseProperty(Tile *property) {
    PropertyNode *cur = this -> ownedProperties;
    if (cur -> prop == property) {
        this -> ownedProperties = cur -> next;
        delete cur;
        return;
    }
    while (cur -> next != nullptr) {
        if (cur -> next -> prop == property) {
            PropertyNode *tmp = cur -> next -> next;
            delete cur -> next;
            cur -> next = tmp;
            return;
        }
    }
}

void Player::giveProperty(Tile *property, Player *receiver) {
    receiver -> getProperty(property);
    this -> loseProperty(property);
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

Property* findProperty(PropertyNode *head, const string & s) {
    PropertyNode *cur = head;
    while (cur != nullptr) {
        if (cur.prop.name == s) {
            return cur.prop;
        }
    }
    return nullptr;
}

void Player::trade(Player *receiver, const string &give, const string &receive) {
    // check if they given inputs are numbers
    bool giveCheck = numCheck(give);
    bool receiveCheck = numCheck(receive);
    // automatically reject if both are numbers
    if (giveCheck && receiveCheck) {
        return;
    }
    else if (giveCheck) {
        // check if the receiver has the property
        Property *tile = findProperty(receiver -> ownedProperties, receive);
        if (tile != nullptr) {
            this -> giveMoney(stoi(give), receiver)
            receiver -> loseProperty(tile);
            this -> receiveProperty(tile);
        }
    }
    else if (receiveCheck) {
         Property *tile = findProperty(this -> ownedProperties, receive);
         if (tile != nullptr) {
            receiver -> giveMoney(stoi(receive), this);
            this -> loseProperty(tile);
            receiver -> receiveProperty(tile);
         }
    }
    else {
        Property *recTile = findProperty(receiver -> ownedProperties, receive);
        Property *giveTile = findProperty(this -> ownedProperties, give);
        if (recTile != nullptr && giveTile != nullptr) {
            this -> loseProperty(giveTile);
            this -> receiveProperty(recTile);
            receiver -> loseProperty(recTile);
            receiver -> receiveProperty(giveTile);
        }
    }
}
int Player::getState() {
    // return current position of the player
    return this -> position;
}
void Player::moveForward(const int distance) {
    // take position mod 40 since the size of the board is 40 tiles
    this -> position = (this -> position + distance) % 40;
}
bool Player::useCup() {
    if (this -> timsCups > 0) {
        --this -> timsCups;
        return true;
    }
    return false;
}
void Player::updateTimsStatus(bool waiting) {
    // update timsWaiting when entering/leaving the Tims line
    this -> timsWaiting = waiting;
    // when entering, set timer to 3
    if (waiting) {
        this -> waitCount = 3;
    }
}

// “playerName, money: <amount>, properties: <property 1>, <property 2>, … ”
ostream & operator<<(ostream & out, const Player &p) {
    out << p.getName() << ", money: " << p.getMoney() << ", properties: ";
    PropertyNode *cur = p.getPropertyNode();
    while (cur != nullptr) {
        out << cur.prop.name << ", ";
    }
    out << ennd;
    return out;
}