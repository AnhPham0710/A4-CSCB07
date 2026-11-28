#ifndef GAME_H
#define GAME_H

#include "Tile.h"
#include "Player.h"
#include "PlayerList.h"

class Game: public Subject {
    PlayerNode *currentPlayer;
    Player bank;
    Tile *tiles;
    int totalActiveCups;
    bool diceRolled;
    bool gameOver;
    public:
        Game(PlayerNode *currentPlayer, Player bank, Tile *tiles, int totalActiceCups, bool diceRolled, bool gameOver);
        ~Game();
        
        void bankruptcy(Player *player);
        void nextPlayer();
        int getTotalCups();
        void setTotalCups(int newCount);
        int rollDice();
        Player getCurrentPlayer();
        bool getGameOver();
        bool getDiceRolled();
        PlayerNode getStatePlayers();
        PropertyNode getStateProperties();
};


#endif