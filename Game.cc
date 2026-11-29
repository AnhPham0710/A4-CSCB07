#include "Game.h"
#include "util.h"
#include "Osap.h"
#include "CampusBuilding.h"
#include "StudentCentre.h"
#include "ArtsAdmin.h"
#include "Residence.h"
#include "TimsLine.h"
#include "AthleticFacility.h"
#include "RaccoonRaid.h"
#include "GoToTims.h"
#include "CoOpFee.h"
#include "Tuition.h"
#include <stdexcept>
#include <string>
#include <sstream>

Game::Game(int totalActiveCups,
           int doubles,
           bool canEndTurn,
           bool gameOver):
        bank{Player("Bank", '@', 999, 9999999)},
        totalActiveCups{totalActiveCups},
        doubles{doubles},
        canEndTurn{canEndTurn},
        gameOver{gameOver} {}

Game::Game(CyclicList<Player> playerlist,
           vector<unique_ptr<Tile>> tiles,
           int totalActiveCups,
           int doubles,
           bool canEndTurn,
           bool gameOver)
    : playerlist{std::move(playerlist)},
      bank{Player("Bank", '@', 999, 9999999)},
      tiles{std::move(tiles)},
      totalActiveCups{totalActiveCups},
      doubles{doubles},
      canEndTurn{canEndTurn},
      gameOver{gameOver} {}

Game::~Game() {}

void Game::bankruptcy(Player *player) {
    Player *anchor = &(playerlist.getCurrent());
    // checking if the current player is the bankrupt one
    if (anchor == player) {
        playerlist.deleteCurrent();
    }
    // cycling through rest of the list to get rid of the bankrupt player
    else {
        playerlist.advance();
        Player *cur = &(playerlist.getCurrent());
        while (cur != anchor) {
            if (cur == player) {
                playerlist.deleteCurrent();
            }
            else {
                playerlist.advance();
            }
            cur = &(playerlist.getCurrent());
        }
    }
    if (playerlist.size() == 1) {
        gameOver = true;
    }
}

void Game::nextPlayer(){
    if (!canEndTurn) throw runtime_error("Cannot end turn before rolling dice");
    playerlist.advance();
    canEndTurn = false;
    doubles = 0;
}

int Game::getTotalCups(){
    return this->totalActiveCups;
}

void Game::setTotalCups(int newCount) {
    totalActiveCups = newCount;
}

void Game::rollDice() {
    int die1 = diceRoll();
    int die2 = diceRoll();
    if (die1 == die2) {
        canEndTurn = false;
        ++doubles;
    }
    else canEndTurn = true;

    int prevPos = getCurrentPlayer().getState();
    getCurrentPlayer().moveForward(die1 + die2);
    int newPos = getCurrentPlayer().getState();
    if (newPos < prevPos) { // crossed OSAP (0).
        // we assume osap is always 0
        Osap* osaptile = static_cast<Osap*>(tiles[0].get());
        getCurrentPlayer().changeMoney(osaptile->getGrant());
    }

    // execute tile.landed(), maybe even get message
    tiles[newPos]->landed(getCurrentPlayer().getName());
    
}



Player &Game::getCurrentPlayer(){
    return playerlist.getCurrent();
}

bool Game::getGameOver(){
    if (playerlist.size() <= 1){
        gameOver = true;
    }
    return gameOver;
}

bool Game::getCanEndTurn(){
    return canEndTurn;
}


Player* Game::findPlayer(const string &s) {
    Player *anchor = &(playerlist.getCurrent());
    playerlist.advance();
    Player *cur = &(playerlist.getCurrent());
    while (cur != anchor) {
        if (cur->getName() == s) {
            return cur;
        }
        else {
            playerlist.advance();
        }
        cur = &(playerlist.getCurrent());
    }
    return nullptr;
}




const CyclicList<Player> &Game::getStatePlayers() {
    return playerlist;
}

const vector<unique_ptr<Tile>> &Game::getStateTiles() {
    return tiles;
}

// note: we are currently hardcoding the positions, but we can worry about fixing that later
// specific game values are also hardcoded
// however, should we change this, OSAP should always be 0
istream & operator>>(istream& in, Game& game ) { //still have to add checks for invalid file
    int numPlayers = 0;
    int totalActiveCups = 0;
    // Player bank {}; // will fix
    while (!(in.eof())) {
        string s;
        getline(in, s);
        numPlayers = stoi(s);
        if (numPlayers < 1){
            cerr << "Invalid number of players" << endl;
            return in;
        }
        CyclicList<Player> list;
        for (int j = 0; j < numPlayers; ++j){
            string name, stimsCups, smoney, sposition, snum;
            char character;
            in >> name;
            in >> character;
            in >> stimsCups;
            in >> smoney;
            in >> sposition;

            bool inTims = false;
            string stimsTime;
            if (sposition == "10") {
                // at tims
                in >> inTims;
                in >> stimsTime;
                if (stoi(stimsTime) < 0 || stoi(stimsTime) > 2) {
                    throw runtime_error("error reading number of turns in tims");
                }
            }
            int money = stoi(smoney);
            int timsCups = stoi(stimsCups);
            totalActiveCups += timsCups;
            unique_ptr<Player> p {new Player{name, character, timsCups, money, {}, 0, stoi(sposition)}};
            list.add(std::move(p));
        }

        vector<unique_ptr<Tile>> tiles {40};
        vector<int> residencecost {0, 25, 50, 100, 200};
        vector<int> athelticfmul {0, 4, 10};
        vector<int> sldistance {-3, -2, -1, 1, 2, 3};
        vector<double> sldprob {1.0/8, 1.0/6, 1.0/6, 1.0/8, 1.0/6, 1.0/6, 1.0/24, 1.0/24}; //still missing probability of tims line and osap
        vector<int> aamoney {-200, -100, -50, 25, 50, 100, 200};
        vector<double> aaprob {1.0/18, 1.0/9, 1.0/6, 1.0/3, 1.0/6, 1.0/9, 1.0/18};

        unique_ptr<Tile> t {new Osap{0, 200}};
        tiles[0] = std::move(t);
        vector<int> chrent {2,10,30,90,160,250};
        unique_ptr<Tile> ch {new CampusBuilding{1, 40, "CH", 2, "Heritage", 50, chrent}};
        tiles[1] = std::move(ch);
        unique_ptr<Tile> sl1 {new StudentCentre{2, sldistance, sldprob, 30, 0}};
        tiles[2] = std::move(sl1);
        vector<int> hhrent {4,20,60,180,320,450};
        unique_ptr<Tile> hh {new CampusBuilding{3, 60, "HH", 2, "Heritage", 50, hhrent}};
        tiles[3] = std::move(hh);
        unique_ptr<Tile> tuition {new Tuition{4, 300, 10}};
        tiles[4] = std::move(tuition);
        unique_ptr<Tile> jf {new Residence{5, 200, "JF", residencecost}};
        tiles[5] = std::move(jf);
        vector<int> llbrent {6,30, 90, 270, 400, 550};
        unique_ptr<Tile> llb {new CampusBuilding{6, 100, "LLB", 3, "Culture", 50, llbrent}};
        tiles[6] = std::move(llb);
        unique_ptr<Tile> aa1 {new ArtsAdmin{7, aamoney, aaprob}};
        tiles[7] = std::move(aa1);
        vector<int> dmgrent {6,30, 90, 270, 400, 550};
        unique_ptr<Tile> dmg {new CampusBuilding{8, 100, "DMG", 3, "Culture", 50, dmgrent}};
        tiles[8] = std::move(dmg);
        vector<int> mlrent {8, 40, 100, 300, 450, 600};
        unique_ptr<Tile> ml {new CampusBuilding{9, 120, "ML", 3, "Culture", 50, mlrent}};
        tiles[9] = std::move(ml);
        unique_ptr<Tile> tims {new TimsLine{10, 50}};
        tiles[10] = std::move(tims);
        vector<int> cfrent {10, 50, 150, 450, 625, 750};
        unique_ptr<Tile> cf {new CampusBuilding{11, 140, "CF", 3, "Outdoors", 100, cfrent}};
        tiles[11] = std::move(cf);
        unique_ptr<Tile> aq {new AthleticFacility{12, 150, "AQ", athelticfmul}};
        tiles[12] = std::move(aq);
        vector<int> umgrent {10, 50, 150, 450, 625, 750};
        unique_ptr<Tile> umg {new CampusBuilding{13, 140, "UMG", 3, "Outdoors", 100, umgrent}};
        tiles[13] = std::move(umg);
        vector<int> bdrent {12, 60, 180, 500, 700, 900};
        unique_ptr<Tile> bd {new CampusBuilding{14, 160, "BD", 3, "Outdoors", 100, bdrent}};
        tiles[14] = std::move(bd);
        unique_ptr<Tile> hc {new Residence{15, 200, "HC", residencecost}};
        tiles[15] = std::move(hc);
        vector<int> hwrent {14, 70, 200, 550, 750, 950};
        unique_ptr<Tile> hw {new CampusBuilding{16, 180, "HW", 3, "Core", 100, hwrent}};
        tiles[16] = std::move(hw);
        unique_ptr<Tile> sl2 {new StudentCentre{17, sldistance, sldprob, 30, 0}};
        tiles[17] = std::move(sl2);
        vector<int> bvrent {14, 70, 200, 550, 750, 950};
        unique_ptr<Tile> bv {new CampusBuilding{18, 180, "BV", 3, "Core", 100, bvrent}};
        tiles[18] = std::move(bv);
        vector<int> acrent {16, 80, 220, 600, 800, 1000};
        unique_ptr<Tile> ac {new CampusBuilding{19, 200, "AC", 3, "Core", 100, acrent}};
        tiles[19] = std::move(ac);
        unique_ptr<Tile> raccoonr {new RaccoonRaid{20}};
        tiles[20] = std::move(raccoonr);
        vector<int> icrent {18, 90, 250, 700, 875, 1050};
        unique_ptr<Tile> ic {new CampusBuilding{21, 220, "IC", 3, "Learning", 150, icrent}};
        tiles[21] = std::move(ic);
        unique_ptr<Tile> aa2 {new ArtsAdmin{22, aamoney, aaprob}};
        tiles[22] = std::move(aa2);
        vector<int> hlrent {18, 90, 250, 700, 875, 1050};
        unique_ptr<Tile> hl {new CampusBuilding{23, 220, "HL", 3, "Learning", 150, hlrent}};
        tiles[23] = std::move(hl);
        vector<int> iarent {20, 100, 300, 750, 925, 1100};
        unique_ptr<Tile> ia {new CampusBuilding{24, 240, "IA", 3, "Learning", 150, iarent}};
        tiles[24] = std::move(ia);
        unique_ptr<Tile> asp {new Residence{25, 200, "ASP", residencecost}};
        tiles[25] = std::move(asp);
        vector<int> evrent {22, 110, 330, 800, 975, 1150};
        unique_ptr<Tile> ev {new CampusBuilding{26, 260, "EV", 3, "North", 150, evrent}};
        tiles[26] = std::move(ev);
        vector<int> syrent {22, 110, 330, 800, 975, 1150};
        unique_ptr<Tile> sy {new CampusBuilding{27, 260, "SY", 3, "North", 150, syrent}};
        tiles[27] = std::move(sy);
        unique_ptr<Tile> tc {new AthleticFacility{28, 150, "TC", athelticfmul}};
        tiles[28] = std::move(tc);
        vector<int> etprent {24, 120, 360, 850, 1025, 1200};
        unique_ptr<Tile> etp {new CampusBuilding{29, 280, "ETP", 3, "North", 150, etprent}};
        tiles[29] = std::move(etp);

        unique_ptr<Tile> gototims {new GoToTims{30, 10}}; //what is go to timsposition?
        tiles[30] = std::move(gototims);

        vector<int> ihrent {26, 130, 390, 900, 1100, 1275};
        unique_ptr<Tile> ih {new CampusBuilding{31, 300, "IH", 3, "Community", 200, ihrent}};
        tiles[31] = std::move(ih);
        vector<int> kwrent {26, 130, 390, 900, 1100, 1275};
        unique_ptr<Tile> kw {new CampusBuilding{32, 300, "KW", 3, "Community", 200, kwrent}};
        tiles[32] = std::move(kw);
        unique_ptr<Tile> sl3 {new StudentCentre{33, sldistance, sldprob, 30, 0}};
        tiles[33] = std::move(sl3);
        vector<int> amrent {28, 150, 450, 1000, 1200, 1400};
        unique_ptr<Tile> am {new CampusBuilding{34, 320, "AM", 3, "Community", 200, amrent}};
        tiles[34] = std::move(am);
        unique_ptr<Tile> koa {new Residence{35, 200, "KOA", residencecost}};
        tiles[35] = std::move(koa);
        unique_ptr<Tile> aa3 {new ArtsAdmin{36, aamoney, aaprob}};
        tiles[36] = std::move(aa3);
        vector<int> swrent {35, 175, 500, 1100, 1300, 1500};
        unique_ptr<Tile> sw {new CampusBuilding{37, 350, "SW", 2, "Flagship", 200, swrent}};
        tiles[37] = std::move(sw);
        unique_ptr<Tile> coopfee {new CoOpFee{38, 150}};
        tiles[38] = std::move(coopfee);
        vector<int> mprent {50, 200, 600, 1400, 1700, 2000};
        unique_ptr<Tile> mp {new CampusBuilding{39, 400, "MP", 2, "Flagship", 200, mprent}};
        tiles[39] = std::move(mp);


        // since the save file requires properties to be named in order, we can just
        // move an index forward
        string line;
        int index = 0;
        while (getline(in, line)){
            istringstream iss(line);
            string tilename, owner, simprovement;
            iss >> tilename >> owner >> simprovement;
            int improvement = stoi(simprovement);

            while (tiles[index]->getName() != tilename) ++index;
            // int index = findProperty(tilename); //will have to add this method
            Property* p = dynamic_cast<Property*>(tiles[index].get());
            if (p == nullptr) throw new runtime_error("could not read the line (is it not a property?): " + line);
            p->assignOwner(owner);
            CampusBuilding* cb = dynamic_cast<CampusBuilding*>(p);
            if (cb != nullptr) {
                cb->updateImprovementCount(improvement);
            }

        }
        Game game{std::move(list), std::move(tiles)};
    }
    return in;

}