#include <iostream>
#include <string>

#include "PlayerNode.h"

PlayerNode::PlayerNode(Player *p, PlayerNode *next) : player{p}, next{next} {}
PlayerNode::~PlayerNode() {
    delete next;
}

Player &getPlayer() {
    return this -> *player;
}
PlayerNode *getNext() {
    return this -> next;
}
void setNext(PlayerNode *other) {
    this -> next = other;
}