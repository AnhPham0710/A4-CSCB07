#ifndef PLAYERNODE_H
#define PLAYERNODE_H
#include <string>
#include <iostream>

class PlayerNode {
    Player *player;
    PlayerNode *next;

public:
    PlayerNode(Player *p, PlayerNode *next);
    ~PlayerNode();
    Player &getPlayer();
    PlayerNode *getNext();
    void setNext(PlayerNode *other);

};

#endif