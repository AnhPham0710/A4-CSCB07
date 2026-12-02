#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include <iostream>
#include <vector>

#include "Property.h"

class Player {
    const std::string playerName;
    const char character;
    int timsCups;
    int money;
    bool timsWaiting;
    int waitCount;
    int position;
    vector<Property*> ownedProperties;

    Property* findProperty(const string &s);
public:
    Player( const std::string & playerName,
            const char character,
            int timsCups,
            int money,
            int position = 0,
            bool timsWaiting = false,
            int waitCount = 0,
            vector<Property*> ownedProperties = {});

    std::string getName() const;
    char getChar() const;
    int getMoney() const;
    int getWorth() const;
    int getPosition() const ;
    int getTimsCup() const ;
    bool getTimswaiting() const ;
    int incrementTims();
    int getWaitcount() const ;
    const vector<Property*> &getProperties() const;
    void changeMoney(int money);
    void giveMoney(int money, Player *receiver);
    // will update property's ownership, returning a mortgage command if mortgaged
    string receiveProperty(Property *property);
    // can throw if property is not owned
    void loseProperty(Property *property);
    // can throw if property is not owned, update property's ownership
    void giveProperty(Property *property, Player *receiver);
    // assumes both player have already agreed on trade, now checking if trade is valid
    void trade(Player *receiver, const std::string &give, const std::string &receive);
    int getState();
    void moveForward(int distance);
    void moveTo(int pos);
    bool useCup();
    void gainCup();
    void updateTimsStatus(bool waiting);
    string mortgage(const string &sproperty);
    string unmortgage(const string &sproperty);
};

// “playerName, money: <amount>, properties: <property 1>, <property 2>, … ”
std::ostream & operator<<(std::ostream & out, const Player &p);

#endif

// i removed dispalyAsset and replace it with operator << since it seems much more fluid rather than just printing
