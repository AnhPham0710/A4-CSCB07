#include "BoardDisplay.h"
#include "Observer.h"
#include "Game.h"

using namespace std;

BoardDisplay::BoardDisplay (Game *game, int *positions, int *improvements, const char *symbols): subject{game}, positions{positions}, improvements{improvements}, symbols{symbols} {
    
}

BoardDisplay::~BoardDisplay(){
    subject->detach(this)
}


void BoardDisplay::notify(){

}


void BoardDisplay::draw(){

}

