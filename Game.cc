#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <utility>
#include <sstream>

using namespace std;

Game::Game(CyclicList<Player> currentPlayer, Player bank, vector<unique_ptr<Tile>> tiles, int totalActiveCups, bool diceRolled, bool gameOver): currentPlayer{move(currentPlayer)}, bank{bank}, tiles{move(tiles)}, totalActiveCups{0}, diceRolled{false}, gameOver{false} {}

Game::~Game() {}

void Game::bankruptcy(Player *player) {
    // this method just removes the player from the list so finish any transaction involving the player before you call this method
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
    currentPlayer.advance();
}

int Game::getTotalCups(){
    return this->totalActiveCups;
}
void Game::setTotalCups(int newCount) {
    totalActiveCups = newCount;

}

void Game::rollDice() {
    srand(time(0));
    int die1 = rand() % 6; //random number from 0 to 5
    die1 += 1; //shift by 1
    int die2 = rand() % 6;
    die2 += 1;
    if (die1 != die2){
        diceRolled = true;
    }
    else{
        diceRolled = false;
    }
    (currentPlayer.getCurrent()).moveForward(die1 + die2);
}



Player &Game::getCurrentPlayer(){
    return currentPlayer.getCurrent();
}

bool Game::getGameOver(){
    return gameOver;
}

bool Game::getDiceRolled(){
    return diceRolled;
}

const CyclicList<Player> &Game::getStatePlayers() {
    return currentPlayer;
}

const vector<unique_ptr<Tile>> &Game::getStateTiles() {
    return tiles;
}



Player* Player::findPlayer(const string &s) {
    continue;
}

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