#ifndef GAME_H
#define GAME_H

#include <memory>
#include <vector>
#include "PropertyManager.h"
#include <optional>
#include "Tile.h"
#include "Player.h"
#include "CyclicList.h"
#include "Subject.h"

class Game: public Subject {
    // TODO: so many functions use ostream, why not make it a field?
    CyclicList<Player> playerlist;
    Player bank;
    vector<unique_ptr<Tile>> tiles;
    vector<unique_ptr<PropertyManager>> managers;
    int totalActiveCups;
    int doubles;
    bool canEndTurn;
    bool gameOver;

    struct DebtContract {
        string debtor;
        string creditor;
        int amount;
    };
    // only one debt may exist at a time. Cant continue without resolving via payment or bankruptcy
    optional<DebtContract> debt;

    // executes all the actions that would occur upon landing.
    // returns messages that must be handled in main
    string parseLand(ostream &o, int pos);
    // moves the player, does not handle what happens on land,
    // but does handle handing out osap.
    // returns new position
    int movePlayer(ostream &o, Player &A, int dist);
    Player *resolvePlayer(const string &name);
    void setDebtContract(const string &debtor, const string &creditor, int amount);
    public:
        Game();
        Game(CyclicList<Player> playerlist,
             vector<unique_ptr<Tile>> tiles,
             vector<unique_ptr<PropertyManager>> managers,
             int totalActiveCups = 0,
             int doubles = 0,
             bool canEndTurn = false,
             bool gameOver = false);
        ~Game();

        // removes current player. Make sure player has finished all transactions first
        void bankrupt(ostream &out);
        // throws a runtime_error if player did not throw dice yet
        void nextPlayer();
        int getTotalCups();
        void setTotalCups(int newCount);
        // rolls the dice for player, prints the on-land message,
        // and returns "commands" that main needs to parse
        string diceAction(ostream &o, int roll1 = 0, int roll2 = 0);
        Player &getCurrentPlayer();
        bool getGameOver();
        bool getCanEndTurn();
        // to use when a player gets sent to tims
        void setCanEndTurn(bool canEndTurn);
        Player* findPlayer(const string &s);
        int findTilePos(string tilename);
        void save(const string &filename);
        const CyclicList<Player> &getStatePlayers();
        const vector<unique_ptr<Tile>> &getStateTiles();
        // parses the msg, consuming items it can deal with.
        // returns messages that must be handled in main
        string parseMsg(ostream &o, string msg);
        bool checkOwnership(Player *p, const string &prop);
        bool canMortgage(const string &prop);
        bool canUnmortgage(const string &prop);
        void buyCoffee(ostream &o);
        // throws runtime_error if improve fails
        void improve(ostream &o, string propname, int amount);
};

std::istream & operator>>(std::istream& in, Game& game );
#endif