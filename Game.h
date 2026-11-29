#ifndef GAME_H
#define GAME_H

#include <vector>
#include "Tile.h"
#include "Player.h"
#include "CyclicList.h"
#include "Subject.h"

class Game: public Subject {
    CyclicList<Player> playerlist;
    Player bank;
    vector<unique_ptr<Tile>> tiles;
    int totalActiveCups;
    int doubles;
    bool canEndTurn;
    bool gameOver;
    public:
        Game(
            int totalActiveCups = 0,
            int doubles = 0,
            bool canEndTurn = false,
            bool gameOver = false
        );
        Game(CyclicList<Player> playerlist,
             vector<unique_ptr<Tile>> tiles,
             int totalActiveCups = 0,
             int doubles = 0,
             bool canEndTurn = false,
             bool gameOver = false);
        ~Game();

        // removes player. Make sure player has finished all transactions first
        void bankruptcy(Player *player);
        // throws a runtime_error if player did not throw dice yet
        void nextPlayer();
        int getTotalCups();
        void setTotalCups(int newCount);
        void rollDice();
        Player &getCurrentPlayer();
        bool getGameOver();
        bool getCanEndTurn();
        Player* findPlayer(const string &s);
        void save(const string &filename);
        const CyclicList<Player> &getStatePlayers();
        const vector<unique_ptr<Tile>> &getStateTiles();
};

std::istream & operator>>(std::istream& in, Game& game );
#endif