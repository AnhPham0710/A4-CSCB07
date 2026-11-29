#include <string>
#include "BoardDisplay.h"
#include "CampusBuilding.h"

using namespace std;

BoardDisplay::BoardDisplay(
        Game *game,
        const vector<char> &symbols
    )
    : game{game}
    , playerPositions{}
    , improvements{vector<int>(40, 0)}
    , symbols{symbols}
    , logo{
         "___________________________________________________ ",
        "|                                                   |",
        "|  ###  ###  ##  ###  ###   ##  ###   ##  #    #  # |",
        "| #    #    #  # #  # #  # #  # #  # #  # #    #  # |",
        "|  ##  #    #### ###  ###  #  # ###  #  # #    #### |",
        "|    # #    #  # # #  #  # #  # #    #  # #     ##  |",
        "| ###   ### #  # #  # ###   ##  #     ##  ####  ##  |",
        "|___________________________________________________|"
    }
{
    // drawing the Board at base state
    DrawEmptyBoard(baseBoard);
    EnterTiles(baseBoard);
    logoDraw(baseBoard);
    game->attach(this);
}

BoardDisplay::~BoardDisplay() {
    game->detach(this);
}


void BoardDisplay::notify(){
    // remove all position to remove bankrupt players
    playerPositions.clear();

    // iterate though cyclicList to update position of remaining players
    const CyclicList<Player> &players = game->getStatePlayers();
    auto it = players.begin();
    for (int i = 0; i < players.size(); ++i, ++it) {
        Player &p = *it;
        playerPositions[p.getChar()] = p.getState();
    }

    const vector<unique_ptr<Tile>> &tiles = game->getStateTiles();
    for (size_t pos = 0; pos < tiles.size(); ++pos) {
        CampusBuilding *c = dynamic_cast<CampusBuilding*>(tiles[pos].get());
        if (c != nullptr) {
            improvements[pos] = c->getImprovementCount();
        } else {
            improvements[pos] = 0;
        }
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
const string TilesDefault[] = {"COLLECT OSAP", "CH", "SL", "HH", "TUITION", "JF", "LLB", "ARTS & ADMIN", "DMG", "ML",
                        "Tims Line", "CF", "AQ", "UMG", "BD", "HC", "HW", "SL", "BV", "AC",
                        "Raccoon Raid", "IC", "ARTS & ADMIN", "HL", "IA", "ASP", "EV", "SY", "TC", "ETP",
                        "GO TO TIMS", "IH", "KW", "SL", "AM", "KOA", "ARTS & ADMIN", "SW", "CO-OP FEE", "MP"};
// fields for board/tile parameter
const int tileWidth = 8; // should be higher than 7
const int tileHeight = 5; // should be higher than 4
const int verticalTiles = 11;
const int horizontalTiles = 11;
int totalTiles = 2 * ((verticalTiles - 1) + (horizontalTiles - 1));

// helper function to draw empty board
void BoardDisplay::DrawEmptyBoard(vector<string> &Board1) {
    int boardHeight = tileHeight * verticalTiles;
    int boardWidth = tileWidth * horizontalTiles;

    // drawing empty board first
    // top border of the board
    Board1.push_back(string(boardWidth + 1, '_'));
    for (int row1 = 1; row1 <= boardHeight; ++row1) {
        Board1.push_back(string(boardWidth + 1, ' '));

        // checking which border the index sits on
        bool edgeRow = (row1 <= tileHeight || row1 > (boardHeight - tileHeight));
        bool tileBottom = (row1 % tileHeight == 0);
        // top border of the bottom-middle tiles
        bool aboveBottomRow = (row1 == (boardHeight - tileHeight));

        for (int col1 = 0; col1 <= boardWidth; ++col1) {
            bool onEdge = (edgeRow || col1 <= tileWidth || col1 >= (boardWidth - tileWidth));

            // side borders
            if (onEdge && col1 % tileWidth == 0) {
                Board1[row1][col1] = '|';
            }
            // bottom border of the tile
            else if (tileBottom && (onEdge || aboveBottomRow)) {
                Board1[row1][col1] = '_';
            }
        }
    }
}

// helper function to enter tile details into the respective spots on the board
void BoardDisplay::EnterTiles(vector<string> &Board1) {
    const vector<unique_ptr<Tile>> &Tiles = game->getStateTiles();
    int row, col;
    for (int pos = 0; pos < static_cast<int>(Tiles.size()); ++pos) {
        const Tile &curTile = *Tiles[pos];
        string name = curTile.getName();
        positionCalc(pos, row, col);
        // check if the tile is Campus Building
        if (dynamic_cast<const CampusBuilding*>(&curTile)) {
            for (int i = 0; i < tileWidth - 1; ++i) {
                Board1[row + 1][col + i] = '-';
            }
            for (size_t i = 0; i < name.size(); ++i) {
                Board1[row + 2][col + i] = name[i];
            }
        }
        else {
            // check if the name of the tile is longer than the tile width
            if (!(static_cast<int>(name.size()) < tileWidth)) {
                int split = name.rfind(' ');
                string str1 = name.substr(0, split);
                string str2 = name.substr(split + 1);
                // input name in separate rows
                for (size_t i = 0; i < str1.size(); ++i) {
                    Board1[row][col + i] = str1[i];
                }
                for (size_t i = 0; i < str2.size(); ++i) {
                    Board1[row + 1][col + i] = str2[i];
                }
            }
            else {
                for (size_t i = 0; i < name.size(); ++i) {
                    Board1[row][col + i] = name[i];
                }
            }
        }
    }
}

// helper function to draw logo in the middle of the board
void BoardDisplay::logoDraw(vector<string> &Board1) {
    logoDraw(Board1, logo);
}

void BoardDisplay::logoDraw(vector<string> &Board1, const vector<string> &logo) {
    // check if the logo is of valid size
    int maxLength = -1;
    int logoHeight = static_cast<int>(logo.size());
    for (const auto &line : logo) {
        if (maxLength < static_cast<int>(line.size())) {
            maxLength = static_cast<int>(line.size());
        }
    }
    if ((maxLength < ((tileWidth * (horizontalTiles - 2)) - 2)) && (logoHeight < ((tileHeight * (verticalTiles - 2)) - 2))) {
        // the logo will be always center-aligned
        int row = ((tileHeight * verticalTiles) + 1 - logoHeight) / 2;
        int logoVertBound = row + logoHeight;
        int lineIndex = 0;
        for (; row < logoVertBound; ++row) {
            int lineLength = static_cast<int>(logo[lineIndex].size());
            int col = ((tileWidth * horizontalTiles) + 1 - lineLength) / 2;
            int logoHorBound = col + lineLength;
            int stringIndex = 0;
            for (; col < logoHorBound; ++col) {
                Board1[row][col] = logo[lineIndex][stringIndex];
                ++stringIndex;
            }
            ++lineIndex;
        }
    }
}


// helper function to calculate where the index of the newBoard should be for each tile
void BoardDisplay::positionCalc(int tile, int &row, int &col) const {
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
    vector<string> newBoard = baseBoard;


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
    for (auto p : playerPositions) {
        // check if the player is removed
        if (p.second < 0) {
            continue;
        }
        positionCalc(p.second, row, col);
        for (int i = 0; i < tileWidth - 1; ++i) {
            if (newBoard[row + 3][col + i] == ' ') {
                newBoard[row + 3][col + i] = p.first;
                break;
            }
            // if all 8 players are on a single tile
            // this may overwrite the last letter of the tile name if it take the entire width but i dont want to think about it for now
            else if (i == (tileWidth - 2)) {
                newBoard[row + 2][col + i] = p.first;
            }
        }
    }

    for (const auto &line : newBoard) {
        out << line << '\n';
    }
    return out;
}

