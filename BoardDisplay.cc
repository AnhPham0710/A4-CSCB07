#include <vector>
#include <iostream>
#include <string>
#include "BoardDisplay.h"
#include "Observer.h"
#include "Game.h"

using namespace std;

BoardDisplay::BoardDisplay (Game *game, const vector<char> &symbols): subject{game}, positions{vector<int>(8, -1)}, improvements{vector<int>(40, 0)}, symbols{symbols} {
    
}

BoardDisplay::~BoardDisplay() {
    // i don't know why you made the destructor detach while the constructor doesnt attach
    // i'll assume the game handles it as its the subject
}


void BoardDisplay::notify(){
    // remove all position to remove bankrupt players
    for (int i = 0; i < 8; ++i) {
        positions[i] = -1;
    }
    // assume there are more than 1 players currently, as any less means the game is over
    PlayerNode *start = subject -> getStatePlayers();
    PropertyNode *curProperty = subject -> getStateProperties();
    positions[start -> getIndex()] = start -> getPosition();

    // updating position of players at their respective index
    PlayerNode *curPlayer = start -> next;
    while (curPlayer != start) {
        positions[curPlayer -> getIndex()] = curPlayer -> getPosition();
        curPlayer = curPlayer -> next;
    }

    // updating improvements of properties
    while (curProperty != nullptr) {
        int curPosition = curProperty -> getProperty() -> getPosition();
        improvements[curPosition] = curProperty -> getProperty() -> getImprovementCount();
        curProperty = curProperty -> next;
    }
}

// drawing orignal board as local variable
const string Board[] = {
        "_________________________________________________________________________________________",
        "|Raccoon|       |ARTS & |       |       |ASP    |       |       |TC     |       |GO TO  |",
        "|Raid   |-------|ADMIN  |-------|-------|       |-------|-------|       |-------|TIMS   |",
        "|       |IC     |       |HL     |IA     |       |EV     |SY     |       |ETP    |       |",
        "|       |       |       |       |       |       |       |       |       |       |       |",
        "|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|",
        "|       |                                                                       |       |",
        "|-------|                                                                       |-------|",
        "|AC     |                                                                       |IH     |",
        "|       |                                                                       |       |",
        "|_______|                                                                       |_______|",
        "|       |                                                                       |       |",
        "|-------|                                                                       |-------|",
        "|BV     |                                                                       |KW     |",
        "|       |                                                                       |       |",
        "|_______|                                                                       |_______|",
        "|SL     |                                                                       |SL     |",
        "|       |                                                                       |       |",
        "|       |                                                                       |       |",
        "|       |                                                                       |       |",
        "|_______|                                                                       |_______|",
        "|       |                                                                       |       |",
        "|-------|                                                                       |-------|",
        "|HW     |                                                                       |AM     |",
        "|       |          ___________________________________________________          |       |",
        "|_______|         |                                                   |         |_______|",
        "|HC     |         |  ###  ###  ##  ###  ###   ##  ###   ##  #    #  # |         |KOA    |",
        "|       |         | #    #    #  # #  # #  # #  # #  # #  # #    #  # |         |       |",
        "|       |         |  ##  #    #### ###  ###  #  # ###  #  # #    #### |         |       |",
        "|       |         |    # #    #  # # #  #  # #  # #    #  # #     ##  |         |       |",
        "|_______|         | ###   ### #  # #  # ###   ##  #     ##  ####  ##  |         |_______|",
        "|       |         |___________________________________________________|         |ARTS & |",
        "|-------|                                                                       |ADMIN  |",
        "|BD     |                                                                       |       |",
        "|       |                                                                       |       |",
        "|_______|                                                                       |_______|",
        "|       |                                                                       |       |",
        "|-------|                                                                       |-------|",
        "|UMG    |                                                                       |SW     |",
        "|       |                                                                       |       |",
        "|_______|                                                                       |_______|",
        "|AQ     |                                                                       |CO-OP  |",
        "|       |                                                                       |FEE    |",
        "|       |                                                                       |       |",
        "|       |                                                                       |       |",
        "|_______|                                                                       |_______|",
        "|       |                                                                       |       |",
        "|-------|                                                                       |-------|",
        "|CF     |                                                                       |MP     |",
        "|       |                                                                       |       |",
        "|_______|_______________________________________________________________________|_______|",
        "|Tims   |       |       |ARTS & |       |JF     |TUITION|       |SL     |       |COLLECT|",
        "|Line   |-------|-------|ADMIN  |-------|       |       |-------|       |-------|OSAP   |",
        "|       |ML     |DMG    |       |LLB    |       |       |HH     |       |CH     |       |",
        "|       |       |       |       |       |       |       |       |       |       |       |",
        "|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|"
};

// tile order version on the assignment description
const string Tiles[] = {"COLLECT OSAP", "CH", "SL", "HH", "TUITION", "JF", "LLB", "ARTS & ADMIN", "DMG", "ML",
                        "Tims Line", "CF", "AQ", "UMG", "BD", "HC", "HW", "SL", "BV", "AC",
                        "Raccoon Raid", "IC", "ARTS & ADMIN", "HL", "IA", "ASP", "EV", "SY", "TC", "ETP",
                        "GO TO TIMS", "IH", "KW", "SL", "AM", "KOA", "ARTS & ADMIN", "SW", "CO-OP FEE", "MP"};
// fields for board/tile parameter
const int tileWidth = 8;
const int tileHeight = 5;
const int verticalTiles = 11;
const int horizontalTiles = 11;
int totalTiles = 2 * ((verticalTiles - 1) + (horizontalTiles - 1));
// Tile *tiles; need some way to get tile placement/names from the game

// helper function to calculate where the index of the newBoard should be for each tile
void BoardDisplay::positionCalc(int tile, int &row, int &col) {
    // bottom tiles
    if (tile < horizontalTiles) {
        row = (verticalTiles - 1) * tileHeight + 1;
        col = (horizontalTiles - 1 - tile) * tileWidth + 1;
    }
    // left tiles
    else if (tile < verticalTiles + horizontalTiles - 2) {
        row = 1 + (verticalTiles + horizontalTiles - 2 - tile) * tileHeight;
        col = 1;

    }
    // top tiles
    else if (tile < verticalTiles + (2 * horizontalTiles) - 2) {
        row = 1;
        col = ((tile - (verticalTiles + horizontalTiles - 2)) * tileWidth) + 1;

    }
    // right tiles
    else {
        row = (tile - (verticalTiles + (2 * horizontalTiles) - 3)) * tileHeight + 1;
        col = ((horizontalTiles - 1) * tileWidth) + 1;
    }
}

ostream & BoardDisplay::draw(ostream & out){
    vector<string> newBoard{begin(Board), end(Board)};
    
    // size of positions and symbols must be equal, as they both represent player at the index

    // adjust improvements
    int row, col;
    for (int tile = 0; tile < totalTiles; ++tile) {
        if (improvements[tile] != 0) {
            positionCalc(tile, row, col);
            for (int imprCount = 0; imprCount < improvements[tile]; ++ imprCount) {
                newBoard[row][col + imprCount] = 'I';
            }
        }
    }

    // adjust player positions
    for (size_t p = 0; p < positions.size(); ++p) {
        // check if the player is removed
        if (positions[p] < 0) {
            continue;
        }
        positionCalc(positions[p], row, col);
        row += 3;
        for (int i = 0; i < tileWidth - 1; ++i) {
            if (newBoard[row][col + i] == ' ') {
                newBoard[row][col + i] = symbols[p];
                break;
            }
        }
    }

    for (auto line : newBoard) {
        out << line << endl;
    }
    return out;
}

