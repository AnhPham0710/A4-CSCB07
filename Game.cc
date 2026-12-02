#include "Game.h"
#include "PropertyManager.h"
#include "TimsLine.h"
#include "util.h"
#include "config.h"
#include "Osap.h"
#include "CampusBuilding.h"

#include <stdexcept>
#include <string>
#include <fstream>
#include <sstream>
#include <utility>

Game::Game():
        bank{Player("BANK", '@', 999, 9999999)},
        tiles{makeBoard()},
        totalActiveCups{0},
        doubles{0},
        canEndTurn{false},
        gameOver{false},
        out{cout}
{
    managers = makeManagers(tiles);
}

Game::Game(CyclicList<Player> playerlist,
           vector<unique_ptr<Tile>> tiles,
           vector<unique_ptr<PropertyManager>> managers,
           int totalActiveCups,
           int doubles,
           bool canEndTurn,
           bool gameOver,
           ostream &out)
    : playerlist{std::move(playerlist)},
      bank{Player("BANK", '@', 999, 9999999)},
      tiles{std::move(tiles)},
      managers{std::move(managers)},
      totalActiveCups{totalActiveCups},
      doubles{doubles},
      canEndTurn{canEndTurn},
      gameOver{gameOver},
      out{out} {}

Game::~Game() {}

Game &Game::operator=(Game &&other) {
    playerlist = std::move(other.playerlist);
    tiles = std::move(other.tiles);
    managers = std::move(other.managers);
    totalActiveCups = other.totalActiveCups;
    doubles = other.doubles;
    canEndTurn = other.canEndTurn;
    gameOver = other.gameOver;
    debt = std::move(other.debt);
    return *this;
}

// helper to find bank or other players
Player *Game::resolvePlayer(const string &name) {
    if (name == "BANK") {
        return &bank;
    }
    return findPlayer(name);
}

vector<Property*> Game::bankrupt() {
    if (!debt) {
        out << "You cannot declare bankruptcy as you are not in debt." << endl;
        return {};
    }
    // copy temp version of debt to be destroyed when out of scope and reset the original
    DebtContract d = *debt;
    debt.reset();

    Player &debtor = *resolvePlayer(d.debtor);
    Player &creditor = *resolvePlayer(d.creditor);

    // sell all improvements at half price that will goes to the creditor
    for (Property *p : debtor.getProperties()) {
        if (auto *cb = dynamic_cast<CampusBuilding*>(p); cb && cb->getImprovementCount() > 0) {
            string r = cb->updateImprovementCount(0); // "payment BANK <owner> <refund>"

            stringstream ss(r);
            int refund = stoi(r.substr(r.rfind(' ') + 1));
            debtor.changeMoney(refund);
            out << "Improvements on " << cb -> getName() << " sold for $" << refund << "." << endl;
        }
    }

    // all the money owned is transferred
    creditor.changeMoney(debtor.getMoney());

    // transfer tims cup accordingly
    int cups = debtor.getTimsCup();
    if (d.creditor == "BANK") {
        totalActiveCups -= cups;
    }
    else {
        for (int i = 0; i < cups; ++i) {
            creditor.incrementTims();
        }
    }

    // transfer properties
    vector<Property*> props = debtor.getProperties();
    vector<Property*> auctionProp = {};
    for (Property *p : props) {
        bool mortgaged = (p -> getImprovementCount() == -1);
        debtor.loseProperty(p);
        creditor.receiveProperty(p);
        p->assignOwner(creditor.getName());

        // creditor pays 10% now to keep it mortgaged
        if (&creditor == &bank) {
            if (mortgaged) {
                p -> unmortgage();
            }
            auctionProp.push_back(p);
        }
        else if (mortgaged) {
            int fee = static_cast<int>(p -> getPrice() * UNMORTGAGE_TAX);
            creditor.giveMoney(fee, &bank);
            out << d.creditor << " paid $" << fee << " to keep " << p->getName() << " mortgaged." << endl;
        }
    }

    playerlist.deleteCurrent();
    canEndTurn = false;
    doubles = 0;
    if (playerlist.size() == 1) gameOver = true;
    notifyObservers();

    out << "The player [" << d.debtor << "] is now removed from the game." << endl;
    return auctionProp;
}

void Game::setDebtContract(const string &debtor, const string &creditor, int amount) {
    debt = DebtContract{debtor, creditor, amount};
}

void Game::nextPlayer(){
    if (!canEndTurn) throw runtime_error("Cannot end turn before rolling dice");
    playerlist.advance();
    canEndTurn = false;
    doubles = 0;
}

string Game::diceAction(int roll1, int roll2) {
    Player &A = getCurrentPlayer();
    int die1 = diceRoll();
    int die2 = diceRoll();
    // custom rolls
    if (roll1 > 0 && roll2 > 0) {
        die1 = roll1;
        die2 = roll2;
    }

    bool atTims = A.getTimswaiting();

    if (die1 == die2) {
        canEndTurn = false;
        ++doubles;
        // can get out of tims by rolling doubles
        if (atTims) {
            A.updateTimsStatus(false);
            out << A.getName() << " finally decided against buying coffee." << endl;
            atTims = false;
        }
    }
    else canEndTurn = true;
    out << "Rolled a " << die1 << " and " << die2 << "!" << endl;

    if (atTims) {
        int waitCount = A.incrementTims();
        if (waitCount == 3) {
            buyCoffee();
            return "";
        }
        out << A.getName() << " did not leave Tims today." << endl;
        return "";
    }

    int newPos = movePlayer(A, die1 + die2);

    return parseLand(newPos);
}

int Game::movePlayer(Player &A, int dist) {
    int prevPos = A.getState();
    A.moveForward(dist);
    int newPos = A.getState();
    if ((dist > 0 && newPos < prevPos) || (dist < 0 && newPos > prevPos)) { // crossed OSAP (0).
        // we assume osap is always 0
        Osap* osaptile = static_cast<Osap*>(tiles[0].get());
        A.changeMoney(osaptile->getGrant());
        out << "Passed by OSAP and gained $" << osaptile->getGrant() << endl;
    }
    return newPos;
}

string Game::parseLand(int pos) {
    out << tiles[pos]->onLandMessage(getCurrentPlayer().getName()) << endl;

    string landed = tiles[pos]->landed(getCurrentPlayer().getName());
    landed = parseMsg(landed);
    return landed;
}

// can take care of: (anything a player does not have agency over)
// payment
// move_to
// move
// timscup
string Game::parseMsg(string msg) {
    stringstream ss{msg};
    string command; ss >> command;
    if (command == "payment") {
        string nameA, nameB;
        int money;
        ss >> nameA >> nameB >> money;
        Player *A = findPlayer(nameA);
        Player *B = findPlayer(nameB);
        if (A == nullptr) {
            if (nameA == "BANK") {
                A = &bank;
            } else {
                throw logic_error("An inexistent player (" + nameA + ") was asked to pay money");
            }
        }
        if (B == nullptr) {
            if (nameB == "BANK") {
                B = &bank;
            } else {
                throw logic_error("An inexistent player (" + nameB + ") was paid");
            }
        }
        // check if the payer is going in debt
        int asset = 0;
        if (money < 0) {
            swap(A, B);
            swap(nameA, nameB);
            money = -money;
        }
        asset = A -> getMoney();
        if (asset < money) {
            setDebtContract(nameA, nameB, money - asset);
            out << nameA << " paid " << nameB << " $" << asset << " and is now indebted to " << nameB << " for $" << money - asset << endl;
            A->giveMoney(asset, B);
        }
        else {
            out << nameA << " paid " << nameB << " $" << money << endl;
            A->giveMoney(money, B);
        }
        return "";
    }
    if (command == "move_to") {
        string nameA;
        int pos;
        ss >> nameA >> pos;
        Player *A = findPlayer(nameA);
        A->moveTo(pos);
        // special case for anything sending player to Tim's
        if (tiles[pos]->getName() == "Tim's Line") {
            A->updateTimsStatus(true);
            out << nameA << " is now stuck at Tim's." << endl;
            return "";
        }
        out << nameA << " moved to " << tiles[pos]->getName() << endl;
        return parseLand(pos);
    }
    if (command == "move") {
        string nameA;
        int dist;
        ss >> nameA >> dist;
        Player *A = findPlayer(nameA);
        int newpos = movePlayer(*A, dist);
        return parseLand(newpos);
    }
    if (command == "timscup") {
        string nameA;
        ss >> nameA;
        Player *A = findPlayer(nameA);
        if (totalActiveCups < MAX_TIM_CUP_AMOUNT) {
            A->gainCup();
            ++totalActiveCups;
            out << "Nevermind, you found a Roll Up the Rim Cup!" << endl;
            return "";
        }
        string remaining;
        getline(ss, remaining);
        return parseMsg(remaining);
    }
    if (command == "athletic") {
        int roll1, roll2, mult;
        string nameA, nameB;
        ss >> roll1 >> roll2 >> mult >> nameA >> nameB;
        int pay = (roll1 + roll2) * mult;
        out << nameA << " used the facility, rolling a ";
        out << roll1 << " and " << roll2 << ", so they must pay ";
        out << (roll1 + roll2) << "*" << mult << " = $" << pay << endl;
        string message = "payment " + nameA + " " + nameB + " " + to_string(pay);
        return parseMsg(message);
    }
    if (command == "cup") {
        Player &A = getCurrentPlayer();
        bool success = A.useCup();
        if (success) {
            A.updateTimsStatus(false);
            out << A.getName() << " used a cup for a free coffee." << endl;
        } else {
            out << "You don't have a cup!" << endl;
        }
        return "";
    }
    return ss.str();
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

void Game::setCanEndTurn(bool canEndTurn) {
    this->canEndTurn = canEndTurn;
}


Player *Game::findPlayer(const string &s) {
    int i = 0;
    for (auto it = playerlist.begin(); i < playerlist.size(); ++i, ++it) {
        if ((*it).getName() == s) return &*it;
    }
    return nullptr;
}

int Game::findTilePos(string tilename) {
    for (size_t i = 0; i < tiles.size(); ++i) {
        if (tiles[i]->getName() == tilename) {
            return i;
        }
    }
    throw invalid_argument(tilename + " doesn't exist");
}

void Game::save(const string &filename) {
    ofstream myFile(filename);
    int numPlayers = playerlist.size();
    string snumPlayers = to_string(numPlayers);
    myFile << snumPlayers << endl;
    for (int i = 0; i < numPlayers; ++i){
        string name, stimsCups, smoney, sposition;
        char character;
        Player *currentp = &(getCurrentPlayer());
        name = getCurrentPlayer().getName();
        character = getCurrentPlayer().getChar();
        stimsCups = to_string(currentp->getTimsCup());
        smoney = to_string(currentp->getMoney());
        sposition = to_string(currentp->getPosition());
        myFile << name << " " << character << " " << stimsCups << " " << smoney << " " << sposition;
        if (currentp->getPosition() == 10) {
            if(currentp->getTimswaiting() == false){
                myFile << " " << '0' << endl;
            }
            else {
                string timsline = to_string(currentp->getWaitcount());
                myFile << " " << '1' << " " << timsline << endl;
            }
        }
        else {
            myFile << endl;
        }
        playerlist.advance();
    }

    for (size_t j = 0; j < tiles.size(); ++j){
        Property *p = dynamic_cast<Property*>(tiles[j].get());
        if(p != nullptr){
            string tname, owner, improvements;
            tname = p->getName();
            owner = p->getOwner();
            improvements = to_string(p->getImprovementCount());
            myFile << tname << " " << owner << " " << improvements << endl;
        }

    }

}

bool Game::checkOwnership(Player *p, const string &prop) {
    for (auto props : p -> getProperties()) {
        if (props -> getName() == prop) {
            return true;
        }
    }
    return false;
}


const CyclicList<Player> &Game::getStatePlayers() {
    return playerlist;
}

const vector<unique_ptr<Tile>> &Game::getStateTiles() {
    return tiles;
}

void Game::buyCoffee() {
    Player &A = getCurrentPlayer();
    out << A.getName() << " waited enough and bought coffee." << endl;
    A.updateTimsStatus(false);
    TimsLine *tl = dynamic_cast<TimsLine*>(tiles[A.getPosition()].get());
    parseMsg("payment " + A.getName() + " BANK " + to_string(tl->getCoffeeCost()));
}

void Game::improve(string propname, int amount) {
    int pos = findTilePos(propname);
    CampusBuilding *cb = dynamic_cast<CampusBuilding*>(tiles[pos].get());
    if (cb == nullptr) throw runtime_error(propname + " cannot be improved.");
    int currentCount = cb->getImprovementCount();
    if (currentCount == -1) throw runtime_error("Cannot improve a mortgaged property.");
    string message = cb->updateImprovementCount(currentCount + amount);
    parseMsg(message);
}

bool Game::isInDebt() const {
    if (debt) {
        return true;
    }
    return false;
}

int Game::debtAmount() const {
    if (debt) {
        return debt -> amount;
    }
    return -1;
}

void Game::payDebt(int amount) {
    resolvePlayer(debt -> debtor)->giveMoney(amount, resolvePlayer(debt -> creditor));
    if (amount < debt -> amount) {
        debt -> amount -= amount;
    }
    else {
        debt.reset();
    }
}

void Game::settleDebt(ostream &out) {
    if (!debt) {
        return;
    }
    Player *debtor = resolvePlayer(debt->debtor);
    // checking for maximum amount of payment that can be made below the threshold
    int pay = min(max(debtor->getMoney(), 0), debt->amount);
    if (pay == 0) {
        return;
    }

    string creditor = debt->creditor;
    payDebt(pay);
    out << debtor->getName() << "Paid $" << pay << " toward the debt owed to " << creditor << ".";
    if (debt) {
        out << " Still owes $" << debt->amount << "." << endl;
    }
    else {
        out << " Debt fully paid!" << endl;
    }
}

// note: we are currently hardcoding the positions, but we can worry about fixing that later
// specific game values are also hardcoded
// however, should we change this, OSAP should always be 0
istream & operator>>(istream& in, Game& game ) { //still have to add checks for invalid file
    int numPlayers = 0;
    int totalActiveCups = 0;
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
            int money = stoi(smoney);
            int timsCups = stoi(stimsCups);
            int position = stoi(sposition);
            totalActiveCups += timsCups;

            string sinTims;
            string stimsTime;
            if (position == 10) {
                // at tims

                in >> sinTims;
                int inTims = stoi(sinTims);
                if (inTims == 1){
                    in >> stimsTime;
                    if (stoi(stimsTime) < 0 || stoi(stimsTime) > 2) {
                    throw runtime_error("error reading number of turns in tims");
                    }
                    unique_ptr<Player> p = make_unique<Player>(name, character, timsCups, money, position, true, stoi(stimsTime));
                    list.add(std::move(p));
                }
                else if (inTims == 0){
                    continue;
                }
                else {
                    throw runtime_error("Wrong Format");
                }
            }

            else {
                unique_ptr<Player> p = make_unique<Player>(name, character, timsCups, money, stoi(sposition));
                list.add(std::move(p));
            }
        }

        vector<unique_ptr<Tile>> tiles = makeBoard();
        vector<unique_ptr<PropertyManager>> managers = makeManagers(tiles);


        // since the save file requires properties to be named in order, we can just
        // move an index forward
        string line;
        int index = 0;
        in.ignore();
        while (getline(in, line)){

            istringstream iss(line);
            string tilename, owner, simprovement;
            iss >> tilename >> owner >> simprovement;
            int improvement = stoi(simprovement);

            while (tiles[index]->getName() != tilename) ++index;
            Property* p = dynamic_cast<Property*>(tiles[index].get());
            if (p == nullptr) throw runtime_error("could not read the line (is it not a property?): " + line);
            if (owner != "BANK") {
                auto it = list.begin();
                for (int i = 0; i < list.size(); ++i, ++it) {
                    if ((*it).getName() == owner) {
                        (*it).receiveProperty(p);
                        break;
                    }
                }
            }
            if (improvement < 0) {
                p->mortgage();
            }
            CampusBuilding* cb = dynamic_cast<CampusBuilding*>(p);
            if (cb != nullptr) {
                if (improvement > 0) {
                    cb->updateImprovementCount(improvement, true);
                }
            }

        }
        list.advance();
        game = Game{std::move(list), std::move(tiles), std::move(managers)};
    }
    return in;

}