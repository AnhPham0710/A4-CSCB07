#include "Game.h"
#include "util.h"
#include "Osap.h"
#include "CampusBuilding.h"

#include <stdexcept>
#include <string>
#include <fstream>
#include <sstream>

Game::Game(int totalActiveCups,
           int doubles,
           bool canEndTurn,
           bool gameOver):
        bank{Player("Bank", '@', 999, 9999999)},
        totalActiveCups{totalActiveCups},
        doubles{doubles},
        canEndTurn{canEndTurn},
        gameOver{gameOver} {}

Game::Game(CyclicList<Player> playerlist,
           vector<unique_ptr<Tile>> tiles,
           int totalActiveCups,
           int doubles,
           bool canEndTurn,
           bool gameOver)
    : playerlist{std::move(playerlist)},
      bank{Player("Bank", '@', 999, 9999999)},
      tiles{std::move(tiles)},
      totalActiveCups{totalActiveCups},
      doubles{doubles},
      canEndTurn{canEndTurn},
      gameOver{gameOver} {}

Game::~Game() {}

void Game::bankruptcy(Player *player) {
    Player *anchor = &(playerlist.getCurrent());
    // checking if the current player is the bankrupt one
    if (anchor == player) {
        playerlist.deleteCurrent();
    }
    // cycling through rest of the list to get rid of the bankrupt player
    else {
        playerlist.advance();
        Player *cur = &(playerlist.getCurrent());
        while (cur != anchor) {
            if (cur == player) {
                playerlist.deleteCurrent();
            }
            else {
                playerlist.advance();
            }
            cur = &(playerlist.getCurrent());
        }
    }
    if (playerlist.size() == 1) {
        gameOver = true;
    }
}

void Game::nextPlayer(){
    if (!canEndTurn) throw runtime_error("Cannot end turn before rolling dice");
    playerlist.advance();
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

    int prevPos = getCurrentPlayer().getState();
    getCurrentPlayer().moveForward(die1 + die2);
    int newPos = getCurrentPlayer().getState();
    if (newPos < prevPos) { // crossed OSAP (0).
        // we assume osap is always 0
        Osap* osaptile = static_cast<Osap*>(tiles[0].get());
        getCurrentPlayer().changeMoney(osaptile->getGrant());
    }

    // execute tile.landed(), maybe even get message
    string landed = tiles[newPos]->landed(getCurrentPlayer().getName());

}



Player &Game::getCurrentPlayer(){
    return playerlist.getCurrent();
}

bool Game::getGameOver(){
    if (playerlist.size() <= 1){
        gameOver = true;
    }
    return gameOver;
}

bool Game::getCanEndTurn(){
    return canEndTurn;
}


Player* Game::findPlayer(const string &s) {
    Player *anchor = &(playerlist.getCurrent());
    playerlist.advance();
    Player *cur = &(playerlist.getCurrent());
    Player *target = nullptr;
    while (cur != anchor) {
        if (cur->getName() == s) {
            target = cur;
        }
        playerlist.advance();
        cur = &(playerlist.getCurrent());
    }

    return target;
}

void Game::save(const string &filename) {
    ofstream myFile(filename);
    int numPlayers = playerlist.size();
    string snumPlayers = to_string(numPlayers);
    myFile << snumPlayers << endl;
    for (int i = 0; i < numPlayers; ++i){
        string name, stimsCups, smoney, sposition;
        char character;
        Player *currentp = &(getCurrentPlayer());
        name = getCurrentPlayer().getName();
        character = getCurrentPlayer().getChar();
        stimsCups = to_string(currentp->getTimsCup());
        smoney = to_string(currentp->getMoney());
        sposition = to_string(currentp->getPosition());
        myFile << name << " " << character << " " << stimsCups << " " << smoney << " " << sposition;
        if (currentp->getPosition() == 10) {
            if(currentp->getTimswaiting() == false){
                myFile << " " << '0' << endl;
            }
            else {
                string timsline = to_string(currentp->getWaitcount());
                myFile << " " << '1' << " " << timsline << endl;  
            }
        }
        else {
            myFile << endl;
        }
        playerlist.advance();
    }

    for (int j = 0; j < tiles.size(); ++j){
        Property *p = dynamic_cast<Property*>(tiles[j].get());
        if(p != nullptr){
            string tname, owner, improvements;
            tname = p->getName();
            owner = p->getOwner();
            improvements = to_string(p->getImprovementCount());
            myFile << tname << " " << owner << " " << improvements << endl;
        }
        
    }

}


const CyclicList<Player> &Game::getStatePlayers() {
    return playerlist;
}

const vector<unique_ptr<Tile>> &Game::getStateTiles() {
    return tiles;
}

// note: we are currently hardcoding the positions, but we can worry about fixing that later
// specific game values are also hardcoded
// however, should we change this, OSAP should always be 0
istream & operator>>(istream& in, Game& game ) { //still have to add checks for invalid file
    int numPlayers = 0;
    int totalActiveCups = 0;
    // Player bank {}; // will fix
    while (!(in.eof())) {
        string s;
        getline(in, s);
        numPlayers = stoi(s);
        if (numPlayers < 1){
            cerr << "Invalid number of players" << endl;
            return in;
        }
        CyclicList<Player> list;
        for (int j = 0; j < numPlayers; ++j){
            string name, stimsCups, smoney, sposition, snum;
            char character;
            in >> name;
            in >> character;
            in >> stimsCups;
            in >> smoney;
            in >> sposition;

            bool inTims = false;
            string stimsTime;
            if (sposition == "10") {
                // at tims
                in >> inTims;
                in >> stimsTime;
                if (stoi(stimsTime) < 0 || stoi(stimsTime) > 2) {
                    throw runtime_error("error reading number of turns in tims");
                }
            }
            int money = stoi(smoney);
            int timsCups = stoi(stimsCups);
            totalActiveCups += timsCups;
            unique_ptr<Player> p {new Player{name, character, timsCups, money, {}, 0, stoi(sposition)}};
            list.add(std::move(p));
        }

        vector<unique_ptr<Tile>> tiles = makeBoard();


        // since the save file requires properties to be named in order, we can just
        // move an index forward
        string line;
        int index = 0;
        while (getline(in, line)){
            istringstream iss(line);
            string tilename, owner, simprovement;
            iss >> tilename >> owner >> simprovement;
            int improvement = stoi(simprovement);

            while (tiles[index]->getName() != tilename) ++index;
            Property* p = dynamic_cast<Property*>(tiles[index].get());
            if (p == nullptr) throw runtime_error("could not read the line (is it not a property?): " + line);
            p->assignOwner(owner);
            CampusBuilding* cb = dynamic_cast<CampusBuilding*>(p);
            if (cb != nullptr) {
                cb->updateImprovementCount(improvement);
            }

        }
        Game game{std::move(list), std::move(tiles)};
    }
    return in;

}