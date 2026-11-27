#include "PlayerList.h"
#include <memory>

PlayerList::PlayerNode::PlayerNode(unique_ptr<Player> p)
    : player{std::move(p)}, next{nullptr}, prev{nullptr} {}

PlayerList::PlayerList(unique_ptr<Player> p)
    : current{make_shared<PlayerNode>(std::move(p))}
{
    current->next = current;
    current->prev = current;
}

void PlayerList::addPlayer(unique_ptr<Player> p) {
    auto temp = make_shared<PlayerNode>(std::move(p));
    // temporarily store next node for readability
    auto n = current->next;
    temp->next = n;
    n->prev = temp;
    current->next = temp;
    temp->prev = current;
    current = current->next;
}

void PlayerList::deleteCurrentPlayer() {
    // temporarily store previous and next node for readability
    auto p = current->prev;
    auto n = current->next;
    p->next = n;
    n->prev = p;
    current = n;
}

Player &PlayerList::getCurrentPlayer() {
    return *current->player;
}