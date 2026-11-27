#ifndef PLAYERLIST_H
#define PLAYERLIST_H
#include "Player.h"
#include <memory>

// A cyclic doubly-linked-list of players
class PlayerList {

    struct PlayerNode {
        unique_ptr<Player> player;
        shared_ptr<PlayerNode> next;
        shared_ptr<PlayerNode> prev;

        PlayerNode(unique_ptr<Player> p);
    };

    shared_ptr<PlayerNode> current;

public:
    // must be constructed with at least 1 player
    PlayerList(unique_ptr<Player> p);
    // adds a player, making it the new current player
    void addPlayer(unique_ptr<Player> p);
    // deletes current player, making the next player current
    void deleteCurrentPlayer();
    Player &getCurrentPlayer();
};

#endif