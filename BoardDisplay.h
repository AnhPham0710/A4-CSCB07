#ifndef BOARD_DISPLAY_H
#define BOARD_DISPLAY_H

#include "Game.h"



class BoardDisplay: public Observer {
    int *positions;
    int *improvements;
    const char *symbols;
    public:
        BoardDisplay (int *positions, int *improvements, const char *symbols);
        ~BoardDisplay();
        void notify() override;
        void draw();
};

#endif