#ifndef BOARD_DISPLAY_H
#define BOARD_DISPLAY_H

#include <vector>
#include <iostream>
#include <map>
#include "Game.h"



class BoardDisplay: public Observer {
    Game *game;
    map<char, int> playerPositions;
    vector<int> improvements;
    vector<char> symbols;
    void positionCalc(int tile, int &row, int &col);
    public:
        BoardDisplay (Game *game, const vector<char> &symbols);
        ~BoardDisplay();
        void notify() override;
        ostream & draw(ostream & out);
};

#endif