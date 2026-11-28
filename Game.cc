#include "Game.h"
#include "util.h"
#include <stdexcept>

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

int Game::rollDice() {
    int die1 = diceRoll();
    int die2 = diceRoll();
    if (die1 == die2) {
        canEndTurn = false;
        ++doubles;
    }
    else canEndTurn = true;
    return die1 + die2;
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