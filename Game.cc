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
        totalActiveCups{totalActiveCups},
        doubles{doubles},
        canEndTurn{canEndTurn},
        gameOver{gameOver} {} // need default ctor for cyclist list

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

void Game::rollDice() {
    int die1 = diceRoll();
    int die2 = diceRoll();
    if (die1 == die2) {
        canEndTurn = false;
        ++doubles;
    }
    else canEndTurn = true;
    getCurrentPlayer().moveForward(die1 + die2);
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


Player* Game::findPlayer(const string &s) {
    Player *anchor = &(currentPlayer.getCurrent());
    currentPlayer.advance();
    Player *cur = &(currentPlayer.getCurrent());
    while (cur != anchor) {
        if (cur->getName() == s) {
            return cur;
        }
        else {
            currentPlayer.advance();
        }
        cur = &(currentPlayer.getCurrent());
    }
    return nullptr;
}




const CyclicList<Player> &Game::getStatePlayers() {
    return currentPlayer;
}

const vector<unique_ptr<Tile>> &Game::getStateTiles() {
    return tiles;
}


istream & operator>>(istream& in, Game& game ) { //still have to add checks for invalid file
    int numPlayers = 0;
    int totalActiveCups = 0;
    Player bank {}; // will fix
    while (!(in.eof())) {
        string s;
        getline(in, s);
        numPlayers = stoi(s);
        if (numPlayers < 1){
            cerr << "Invalid number of players" << endl;
            return in;
        }
        CyclicList<Player> list{nullptr};
        for (int j = 0; j < numPlayers; ++j){
            string name, character, stimsCups, smoney, position, snum;
            in >> name;
            in >> character;
            in >> stimsCups;
            in >> smoney;
            in >> position;
            // add check for player on tims line
            int money = stoi(smoney);
            int timsCups = stoi(stimsCups);
            totalActiveCups += timsCups;
            unique_ptr<Player> p {new Player{name, character, timsCups, money, position}};
            list.add(move(p));
        }
        
        vector<unique_ptr<Tile>> tiles {40}; 
        vector<int> residencecost {0, 25, 50, 100, 200};
        vector<int> athelticfmul {0, 4, 10};
        vector<int> sldistance {-3, -2, -1, 1, 2, 3}; //go to tims line and advance to collect osap how??
        vector<double> sldprob {1/8, 1/6, 1/6, 1/8, 1/6, 1/6}; //still missing probability of tims line and osap
        vector<int> aamoney {-200, -100, -50, 25, 50, 100, 200};
        vector<double> aaprob {1/18, 1/9, 1/6, 1/3, 1/6, 1/9, 1/18};

        unique_ptr<Tile> t {new Osap{0, 200}};
        tiles[0] = move(t);
        vector<int> chrent {2,10,30,90,160,250};
        unique_ptr<Tile> ch {new CampusBuilding{1, 40, "CH", 2, "Heritage", 50, chrent}};
        tiles[1] = move(ch);
        unique_ptr<Tile> sl1 {new StudentCentre{2, sldistance, sldprob}};
        tiles[2] = move(sl1);
        vector<int> hhrent {4,20,60,180,320,450};
        unique_ptr<Tile> hh {new CampusBuilding{3, 60, "HH", 2, "Heritage", 50, hhrent}};
        tiles[3] = move(hh);
        unique_ptr<Tile> tuition {new Tuition{4, 300, 10}};
        tiles[4] = move(tuition);
        unique_ptr<Tile> jf {new Residence{5, 200, "JF", residencecost}};
        tiles[5] = move(jf);
        vector<int> llbrent {6,30, 90, 270, 400, 550};
        unique_ptr<Tile> llb {new CampusBuilding{6, 100, "LLB", 3, "Culture", 50, llbrent}};
        tiles[6] = move(llb);
        unique_ptr<Tile> aa1 {new ArtsAdmin{7, aamoney, aaprob}};
        tiles[7] = move(aa1);
        vector<int> dmgrent {6,30, 90, 270, 400, 550};
        unique_ptr<Tile> dmg {new CampusBuilding{8, 100, "DMG", 3, "Culture", 50, dmgrent}};
        tiles[8] = move(dmg);
        vector<int> mlrent {8, 40, 100, 300, 450, 600};
        unique_ptr<Tile> ml {new CampusBuilding{9, 120, "ML", 3, "Culture", 50, mlrent}};
        tiles[9] = move(ml);
        unique_ptr<Tile> tims {new TimsLine{10, 50}};
        tiles[10] = move(tims);
        vector<int> cfrent {10, 50, 150, 450, 625, 750};
        unique_ptr<Tile> cf {new CampusBuilding{11, 140, "CF", 3, "Outdoors", 100, cfrent}};
        tiles[11] = move(cf);
        unique_ptr<Tile> aq {new AthleticFacility{12, 150, "AQ", athelticfmul}};
        tiles[12] = move(aq);
        vector<int> umgrent {10, 50, 150, 450, 625, 750};
        unique_ptr<Tile> umg {new CampusBuilding{13, 140, "UMG", 3, "Outdoors", 100, umgrent}};
        tiles[13] = move(umg);
        vector<int> bdrent {12, 60, 180, 500, 700, 900};
        unique_ptr<Tile> bd {new CampusBuilding{14, 160, "BD", 3, "Outdoors", 100, bdrent}};
        tiles[14] = move(bd);
        unique_ptr<Tile> hc {new Residence{15, 200, "HC", residencecost}};
        tiles[15] = move(hc);
        vector<int> hwrent {14, 70, 200, 550, 750, 950};
        unique_ptr<Tile> hw {new CampusBuilding{16, 180, "HW", 3, "Core", 100, hwrent}};
        tiles[16] = move(hw);
        unique_ptr<Tile> sl2 {new StudentCentre{17, sldistance, sldprob}};
        tiles[17] = move(sl2);
        vector<int> bvrent {14, 70, 200, 550, 750, 950};
        unique_ptr<Tile> bv {new CampusBuilding{18, 180, "BV", 3, "Core", 100, bvrent}};
        tiles[18] = move(bv);
        vector<int> acrent {16, 80, 220, 600, 800, 1000};
        unique_ptr<Tile> ac {new CampusBuilding{19, 200, "AC", 3, "Core", 100, acrent}};
        tiles[19] = move(ac);
        unique_ptr<Tile> raccoonr {new RaccoonRaid{20}};
        tiles[20] = move(raccoonr);
        vector<int> icrent {18, 90, 250, 700, 875, 1050};
        unique_ptr<Tile> ic {new CampusBuilding{21, 220, "IC", 3, "Learning", 150, icrent}};
        tiles[21] = move(ic);
        unique_ptr<Tile> aa2 {new ArtsAdmin{22, aamoney, aaprob}};
        tiles[22] = move(aa2);
        vector<int> hlrent {18, 90, 250, 700, 875, 1050};
        unique_ptr<Tile> hl {new CampusBuilding{23, 220, "HL", 3, "Learning", 150, hlrent}};
        tiles[23] = move(hl);
        vector<int> iarent {20, 100, 300, 750, 925, 1100};
        unique_ptr<Tile> ia {new CampusBuilding{24, 240, "IA", 3, "Learning", 150, iarent}};
        tiles[24] = move(ia);
        unique_ptr<Tile> asp {new Residence{25, 200, "ASP", residencecost}};
        tiles[25] = move(asp);
        vector<int> evrent {22, 110, 330, 800, 975, 1150};
        unique_ptr<Tile> ev {new CampusBuilding{26, 260, "EV", 3, "North", 150, evrent}};
        tiles[26] = move(ev);
        vector<int> syrent {22, 110, 330, 800, 975, 1150};
        unique_ptr<Tile> sy {new CampusBuilding{27, 260, "SY", 3, "North", 150, syrent}};
        tiles[27] = move(sy);
        unique_ptr<Tile> tc {new AthleticFacility{28, 150, "TC", athelticfmul}};
        tiles[28] = move(tc);
        vector<int> etprent {24, 120, 360, 850, 1025, 1200};
        unique_ptr<Tile> etp {new CampusBuilding{29, 280, "ETP", 3, "North", 150, etprent}};
        tiles[29] = move(etp);

        unique_ptr<Tile> gototims {new GoToTims{30, 10}}; //what is go to timsposition?
        tiles[30] = move(gototims);

        vector<int> ihrent {26, 130, 390, 900, 1100, 1275};
        unique_ptr<Tile> ih {new CampusBuilding{31, 300, "IH", 3, "Community", 200, ihrent}};
        tiles[31] = move(ih);
        vector<int> kwrent {26, 130, 390, 900, 1100, 1275};
        unique_ptr<Tile> kw {new CampusBuilding{32, 300, "KW", 3, "Community", 200, kwrent}};
        tiles[32] = move(kw);
        unique_ptr<Tile> sl3 {new StudentCentre{33, sldistance, sldprob}};
        tiles[33] = move(sl3);
        vector<int> amrent {28, 150, 450, 1000, 1200, 1400};
        unique_ptr<Tile> am {new CampusBuilding{34, 320, "AM", 3, "Community", 200, amrent}};
        tiles[34] = move(am);
        unique_ptr<Tile> koa {new Residence{35, 200, "KOA", residencecost}};
        tiles[35] = move(koa);
        unique_ptr<Tile> aa3 {new ArtsAdmin{36, aamoney, aaprob}};
        tiles[36] = move(aa3);
        vector<int> swrent {35, 175, 500, 1100, 1300, 1500};
        unique_ptr<Tile> sw {new CampusBuilding{37, 350, "SW", 2, "Flagship", 200, swrent}};
        tiles[37] = move(sw);
        unique_ptr<Tile> coopfee {new CoOpFee{38, 150}};
        tiles[38] = move(coopfee);
        vector<int> mprent {50, 200, 600, 1400, 1700, 2000};
        unique_ptr<Tile> mp {new CampusBuilding{39, 400, "MP", 2, "Flagship", 200, mprent}};
        tiles[39] = move(mp);
        


        string line;
        while (getline(in, line)){
            istringstream iss(line);
            string tilename, owner, simprovement;
            iss >> tilename >> owner >> simprovement;
            int improvement = stoi(simprovement);
            int index = findProperty(tilename); //will have to add this method
            tiles[index]->assignOwner(owner);
            tiles[index]->setImprovementCount(improvement);

        }
        Game game{move(list), bank, move(tiles)};
    }
    return in;
 
}