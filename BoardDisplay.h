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
    std::vector<std::string> baseBoard;
    std::vector<std::string> logo;
    void positionCalc(int tile, int &row, int &col) const;
    void DrawEmptyBoard(std::vector<std::string> &baseBoard);
    void EnterTiles(std::vector<std::string> &baseBoard);
    void logoDraw(std::vector<std::string> &Board1);
    void logoDraw(std::vector<std::string> &Board1, const std::vector<std::string> &logo);
    public:
        BoardDisplay (Game *game, const vector<char> &symbols);
        ~BoardDisplay();
        void notify() override;
        ostream & draw(ostream & out);
};

#endif