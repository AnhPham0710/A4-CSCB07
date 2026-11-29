#include "Game.h"
#include "util.h"
#include <stdexcept>
#include <string>
#include <sstream>

Game::Game(CyclicList<Player> currentPlayer,
           Player bank,
           vector<unique_ptr<Tile>> tiles,
           int totalActiveCups,
           int doubles,
           bool canEndTurn,
           bool gameOver)
    : currentPlayer{std::move(currentPlayer)},
      bank{bank},
      tiles{std::move(tiles)},
      totalActiveCups{totalActiveCups},
      doubles{doubles},
      canEndTurn{canEndTurn},
      gameOver{gameOver} {}

Game::~Game() {}

void Game::bankruptcy(Player *player) {
    Player *anchor = &(currentPlayer.getCurrent());
    // checking if the current player is the bankrupt one
    if (anchor == player) {
        currentPlayer.deleteCurrent();
    }
    // cycling through rest of the list to get rid of the bankrupt player
    else {
        currentPlayer.advance();
        Player *cur = &(currentPlayer.getCurrent());
        while (cur != anchor) {
            if (cur == player) {
                currentPlayer.deleteCurrent();
            }
            else {
                currentPlayer.advance();
            }
            cur = &(currentPlayer.getCurrent());
        }
    }
}

void Game::nextPlayer(){
    if (!canEndTurn) throw runtime_error("Cannot end turn before rolling dice");
    currentPlayer.advance();
    canEndTurn = false;
    doubles = 0;
}

int Game::getTotalCups(){
    return this->totalActiveCups;
}

void Game::setTotalCups(int newCount) {
    totalActiveCups = newCount;
}

void Game::rollDice() {
    int die1 = diceRoll();
    int die2 = diceRoll();
    if (die1 == die2) {
        canEndTurn = false;
        ++doubles;
    }
    else canEndTurn = true;
    getCurrentPlayer().moveForward(die1 + die2);
}



Player &Game::getCurrentPlayer(){
    return currentPlayer.getCurrent();
}

bool Game::getGameOver(){
    return gameOver;
}

bool Game::getCanEndTurn(){
    return canEndTurn;
}

const CyclicList<Player> &Game::getStatePlayers() {
    return currentPlayer;
}

const vector<unique_ptr<Tile>> &Game::getStateTiles() {
    return tiles;
}



// Player* Player::findPlayer(const string &s) {
//     continue;
// }

istream & operator>>(istream& in, Game& game ) { //still have to add checks for invalid file
    int numPlayers = 0;
    int totalActiveCups = 0;
    Player bank; // will fix
    while (!(in.eof())) {
        string s;
        getline(in, s);
        numPlayers = stoi(s);
        if (numPlayers < 1){
            cerr << "Invalid number of players" << endl;
            return in;
        }
        CyclicList<Player> list{nullptr};
        for (int j = 0; j < numPlayers; ++j){
            string name, character, stimsCups, smoney, position, snum;
            in >> name;
            in >> character;
            in >> stimsCups;
            in >> smoney;
            in >> position;
            // add check for player on tims line
            int money = stoi(smoney);
            int timsCups = stoi(stimsCups);
            totalActiveCups += timsCups;
            Player p = {name, character, timsCups, money, position};
            list.add(p);
        }
        
        vector<unique_ptr<Tile>> tiles; 
        //placeholder for initialize empty vector of tiles (with name and position but no owners or improvemnents) i think we should have a method for this?
        string line;
        while (getline(in, line)){
            istringstream iss(line);
            string tilename, owner, simprovement;
            iss >> tilename >> owner >> simprovement;
            int improvement = stoi(simprovement);
            Property *t = findProperty(tilename); //will have to add this method
            t->assignOwner(owner);
            t->setImprovementCount(improvement);

        }
        Game game{list, bank, tiles, totalActiveCups, false, false};
    }
    return in;
 
}