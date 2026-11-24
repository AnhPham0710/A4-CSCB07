#ifndef GAME_H
#define GAME_H

#include "Tile.h"
#include "Player.h"
#include "PlayerNode.h"

class Game: public Subject {
    PlayerNode *currentPlayer;
    Player bank;
    Tile *tiles;
    bool diceRolled;
    int totalActiveCups;
    bool gameOver;
    public:
        Game(PlayerNode *currentPlayer, Player bank, Tile *tiles, bool diceRolled, int totalActiceCups, bool gameOver);
        ~Game();
        
        void bankruptcy(Player *player);
        void nextPlayer();
        int getTotalCups();
        void setTotalCups(int newCount);
        int rollDice();
};


#endif