#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include <iostream>

class Player {
    const std::string playerName;
    const char character;
    int timsCups;
    int money;
    PropertyNode *ownedProperties;
    bool timsWaiting;
    int waitCount;
    int worth;
    int position;
public:
    Player( const std::string & playerName, const char character, int timsCups, int money, PropertyNode *ownedProperties, bool timsWaiting, int waitCount, int worth, int position );
    virtual ~Player();

    std::string getName();
    int getMoney();
    PropertyNode* getProperty();
    void changeMoney(int money);
    void giveMoney(int money, Player *receiver);
    void receiveProperty(Tile *property);
    void loseProperty(Tile *property, Player *receiver);
    void giveProperty(Tile *property, Player *receiver);
    void trade(Player *receiver, const std::string &give, const std::string &receive);
    int getState();
    void moveForward(int distance);
    bool useCup();
    void updateTimsStatus(bool waiting);

};

// “playerName, money: <amount>, properties: <property 1>, <property 2>, … ”
std::ostream & operator<<(std::ostream & out, const Player &p);

#endif

// i removed dispalyAsset and replace it with operator << since it seems much more fluid rather than just printing
