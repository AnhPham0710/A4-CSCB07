#ifndef GAME_H
#define GAME_H

#include <vector>
#include "Tile.h"
#include "Player.h"
#include "CyclicList.h"
#include "Subject.h"

class Game: public Subject {
    CyclicList<Player> currentPlayer;
    Player bank;
    vector<unique_ptr<Tile>> tiles;
    int totalActiveCups;
    bool diceRolled;
    bool gameOver;
    public:
        Game(CyclicList<Player> currentPlayer, Player bank, vector<unique_ptr<Tile>> tiles, int totalActiveCups, bool diceRolled, bool gameOver);
        ~Game();
        
        void bankruptcy(Player *player);
        void nextPlayer();
        int getTotalCups();
        void setTotalCups(int newCount);
        void rollDice();
        Player &getCurrentPlayer();
        bool getGameOver();
        bool getDiceRolled();
        const CyclicList<Player> &getStatePlayers();
        const vector<unique_ptr<Tile>> &getStateTiles();
};

std::istream & operator>>(std::istream& in, Game& game );
#endif