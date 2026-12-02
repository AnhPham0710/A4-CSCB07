#ifndef GAME_H
#define GAME_H

#include "CyclicList.h"
#include "Player.h"
#include "PropertyManager.h"
#include "Subject.h"
#include "Tile.h"

#include <memory>
#include <vector>
#include <optional>

class Game: public Subject {
    CyclicList<Player> playerlist;
    Player bank;
    vector<unique_ptr<Tile>> tiles;
    vector<unique_ptr<PropertyManager>> managers;
    int totalActiveCups;
    int doubles;
    bool canEndTurn;
    bool gameOver;
    ostream &out;

    struct DebtContract {
        string debtor;
        string creditor;
        int amount;
    };
    // only one debt may exist at a time. Cant continue without resolving via payment or bankruptcy
    optional<DebtContract> debt;

    // executes all the actions that would occur upon landing.
    // returns messages that must be handled in main
    string parseLand(int pos);
    // moves the player, does not handle what happens on land,
    // but does handle handing out osap.
    // returns new position
    int movePlayer(Player &A, int dist);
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
             bool gameOver = false,
             ostream &out = cout);
        ~Game();
        Game &operator=(Game &&other);

        void movelist(CyclicList<Player> list, vector<unique_ptr<Tile>> tiles, vector<unique_ptr<PropertyManager>> managers);
        // removes current player. All assets gets liquidated at transfer to creditor. Return vector of properties that went to bank in liquidation
        pair<string, vector<Property*>> bankrupt();
        // throws a runtime_error if player did not throw dice yet
        void nextPlayer();
        // rolls the dice for player, prints the on-land message,
        // and returns "commands" that main needs to parse
        string diceAction(int roll1 = 0, int roll2 = 0);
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
        string parseMsg(string msg);
        bool checkOwnership(Player *p, const string &prop);
        void buyCoffee();
        // throws runtime_error if improve fails
        void improve(string propname, int amount);
        bool isInDebt() const;
        int debtAmount() const;
        // if amount is greater than the amount owed, it will just pay off accordingly
        void payDebt(int amount);
        void settleDebt(ostream &out);
        Player *getBank();
};

std::istream & operator>>(std::istream& in, Game& game );
#endif