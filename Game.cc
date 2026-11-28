#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <utility>

using namespace std;

Game::Game(CyclicList<Player> currentPlayer, Player bank, vector<unique_ptr<Tile>> tiles, int totalActiceCups, bool diceRolled, bool gameOver): currentPlayer{move(currentPlayer)}, bank{bank}, tiles{move(tiles)}, totalActiveCups{0}, diceRolled{false}, gameOver{false} {}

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

int Game::rollDice() {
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
    return die1 + die2;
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