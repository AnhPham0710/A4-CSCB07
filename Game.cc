#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>

using namespace std;

Game::Game(PlayerNode *currentPlayer, Player bank, Tile *tiles, int totalActiveCups, bool diceRolled, bool gameOver): currentPlayer{currentPlayer}, bank{bank}, tiles{tiles}, totalActiveCups{0}, diceRolled{false}, gameOver{false} {}

Game::~Game(){
    delete currentPlayer;
    delete [] tiles;
}

void Game::bankruptcy(Player *player) {
    if (currentPlayer == nullptr){
        return;
    }
    PlayerNode *p = currentPlayer;
    PlayerNode *tr = currentPlayer -> getNext();
    if (&(p->getPlayer()) == player){ //compare the adress of current node and target player
        currentPlayer = tr;
        delete p;
    }
    else {
        while (tr != nullptr){
            if (&(tr->getPlayer()) == player){
                p->setNext(tr ->getNext());
                delete tr;
                break;
            }
            p = tr;
            tr = tr->getNext();
        }
    }
  
}

void Game::nextPlayer(){
    currentPlayer = currentPlayer->getNext();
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



Player Game::getCurrentPlayer(){
    return currentPlayer->getPlayer();
}

bool Game::getGameOver(){
    return gameOver;
}

bool Game::getDiceRolled(){
    return diceRolled;
}

PlayerNode* Game::getStatePlayers() {
    return this -> currentPlayer;
}

PropertyNode* Game::getStateProperties() {
    return this -> tiles;
}