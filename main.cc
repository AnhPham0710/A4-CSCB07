#include "CampusBuilding.h"
#include "CyclicList.h"
#include "Game.h"
#include "Property.h"
#include "PropertyManager.h"
#include "util.h"
#include "BoardDisplay.h"
#include "config.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <fstream>
#include <memory>


using namespace std;
// unique_ptr<Game> game;
Game game;
bool load = false;
bool testmode = false;

// forward declare some functions
void parseArgs(int argc, char **argv);
void newGame();
void parseMsg(string msg, Player *cur);
void auction(Property *prop);
bool isNum(const string &s);
Property *findProp(const string &s);
bool isOwner(const string &prop, const string &player);
bool isImpro(Property *p);

int main(int argc, char ** argv) {
    parseArgs(argc, argv);
    if (!load) newGame();

    BoardDisplay display{game, {}};

    while(!(game.getGameOver())){
        string cmd;
        int count = 0;
        bool turn = true;
        while (turn){
            Player *currentp = &(game.getCurrentPlayer());
            // update the board and print
            cout << "(press enter to continue) " << endl;
            cin.ignore(9999, '\n');
            game.notifyObservers();
            display.draw(cout);
            if (currentp->getTimswaiting()) {
                cout << "You are currently stuck at Tim's. You have been here for " << currentp->getWaitcount() << " turns." << endl;
                cout << "Note, you have " << currentp->getTimsCup() << " cups available. Type <cup> to use a cup and get out of the line." << endl;
                cout << "You can also type <pay> to buy a coffee and leave." << endl << endl;
            }
            if (game.isInDebt()) {
                game.payDebt(currentp->getMoney());
                if (game.debtAmount() > 0) {
                    cout << "Note, you are currently $" << game.debtAmount() << " in debt. You must resolve this before continuing." << endl << endl;
                }
            }
            cout << "Please enter valid command, '" << currentp -> getName() <<"' : ";
            cin >> cmd;
            if (cin.fail() || cmd == "quit" ) { // Game ends when EOF or command quit
                return 0;
            }
            else if (cmd == "cup" && currentp->getTimswaiting()) {
                game.parseMsg("cup");
            }
            else if (cmd == "pay" && currentp->getTimswaiting()) {
                game.buyCoffee();
            }
            else if (cmd == "roll" ){
                if (game.getCanEndTurn()) {
                    cout << "You have already rolled for this turn" << endl;
                    cin.ignore(9999, '\n');
                    continue;
                }
                if (game.isInDebt()) {
                    cout << "You are in debt, and are forbidden to roll." << endl;
                    cin.ignore(9999, '\n');
                    continue;
                }
                int roll1 = 0, roll2 = 0;
                if (testmode) {
                    string line;
                    getline(cin, line);
                    stringstream ss(line);
                    ss >> roll1 >> roll2;
                }
                if (++count >= 3 && roll1 == roll2) {
                    game.setCanEndTurn(true);
                    cout << currentp->getName() << " has been up for too long. They *need* coffee." << endl;
                    int timsPos = game.findTilePos("Tim's Line");
                    game.parseMsg("move_to " + currentp->getName() + " " + to_string(timsPos));
                    continue;
                }
                string msg = game.diceAction(roll1, roll2);
                parseMsg(msg, currentp);
            }
            else if (cmd == "next") { //current player declaring the end of their turn
                if (game.getCanEndTurn()) {
                    if (game.isInDebt()){
                        cout << "You cannot pass turn while in debt. Please raise funds to pay off debt or declare bankruptcy" << endl;
                        cin.ignore(9999, '\n');
                        continue;
                    }
                    game.nextPlayer();
                    count = 0;
                    break;
                }
                else {
                    cout << "Please roll the dice before using the 'next' command" << endl;
                }
                cin.ignore(9999, '\n');
            }

            else if (cmd == "trade") { //current player initiates a trade
                // TODO: should autoreject if other properties of same color have improvements
                string receiver, give, receive, extra;
                string line;

                getline(cin, line);
                stringstream ss(line);

                // check against invalid input
                if (!(ss >> receiver >> give >> receive) || (ss >> extra)) {
                    cout << "Wrong format." << endl;
                    cout << "Format: trade <name> <give> <receive>" << endl;
                    continue;
                }

                Player *receiverp = game.findPlayer(receiver);
                if (receiverp == nullptr){
                    cout << "The player you are trying to trade with does not exist." << endl;
                    continue;
                }
                if (receiverp == currentp) {
                    cout << "You cannot trade against yourself, " << receiver << "." << endl;
                    continue;
                }
                // check what the player is offering is valid
                if (isNum(give) && isNum(receive)) {
                    cout << "Trade does not allow exchange of money." << endl;
                    continue;
                }
                if ((isNum(give) && currentp -> getMoney() < stoi(give)) || (!isNum(give) && !isOwner(give, currentp -> getName()))) {
                    cout << "Player '" << currentp -> getName() << "' does not own what they are offering." << endl;
                    continue;
                }
                if ((isNum(receive) && receiverp -> getMoney() < stoi(receive)) || (!isNum(receive) && !isOwner(receive, receiver))) {
                    cout << "Player '" << receiver << "' does not own what they were requested." << endl;
                    continue;
                }
                // i am assuming that the improvement that prevents property trade is for Campus Buildings only. If im wrong, feel free to remove dynamic_cast
                if ((!isNum(receive) && isImpro(findProp(receive)))  || (!isNum(give) && isImpro(findProp(give)))) {
                    cout << "Trade of improved property is forbidden." << endl;
                    continue;
                }
                // check the player's improvements of the same type to ensure they don't have improvements
                bool abort = false;
                if (!isNum(give)) {
                    Property *giveprop = findProp(give);
                    for (auto p : currentp->getProperties()) {
                        CampusBuilding *cb = dynamic_cast<CampusBuilding*>(p);
                        CampusBuilding *givecb = dynamic_cast<CampusBuilding*>(giveprop);
                        if (cb && givecb
                            && cb->getMonopolyBlock() == givecb->getMonopolyBlock()
                            && givecb->getImprovementCost() > 0) {
                            cout << "Cannot trade: other properties in the same monopoly block as '" + give + "' have properties." << endl;
                            abort = true;
                            break;
                        }
                    }
                }
                if (!isNum(receive)) {
                    Property *receiveprop = findProp(receive);
                    for (auto p : currentp->getProperties()) {
                        CampusBuilding *cb = dynamic_cast<CampusBuilding*>(p);
                        CampusBuilding *receivecb = dynamic_cast<CampusBuilding*>(receiveprop);
                        if (cb && receivecb && cb->getMonopolyBlock() == receivecb->getMonopolyBlock() && receivecb->getImprovementCost() > 0) {
                            cout << "Cannot trade: other properties in the same monopoly block as '" + receive + "' have properties." << endl;
                            abort = true;
                            break;
                        }
                    }
                }
                if (abort) continue;
                // tax players that are receiving mortgaged property
                int giveTax = 0; // tax of property given out
                int receiveTax = 0; // tax of property received
                Property *giveProp = nullptr;
                if (!isNum(give)) {
                    giveProp = findProp(give);
                    if (giveProp -> getImprovementCount() == -1) {
                        giveTax = giveProp -> getPrice() * UNMORTGAGE_TAX;
                    }
                }
                Property *receiveProp = nullptr;
                if (!isNum(receive)) {
                    receiveProp = findProp(receive);
                    if (receiveProp -> getImprovementCount() == -1) {
                        receiveTax = receiveProp -> getPrice() * UNMORTGAGE_TAX;
                    }
                }
                if (giveTax > 0 || receiveTax > 0) {
                    int givePay = isNum(give) ? stoi(give) : 0;
                    int receivePay = isNum(receive) ? stoi(receive) : 0;
                    if (receiverp -> getMoney() < giveTax + receivePay) {
                        cout << receiver << " cannot pay mortgage tax." << endl;
                        continue;
                    }
                    if (currentp -> getMoney() < receiveTax + givePay) {
                        cout << currentp -> getName() << " cannot pay mortgage tax." << endl;
                        continue;
                    }
                }
                if (receiveTax > 0) {
                    cout << "Player '" << currentp -> getName() << "' you will be taxed $" << receiveTax << " for receiving mortgaged property." << endl;
                }
                // confirm acceptance of trade request
                char response;
                if (giveTax > 0) {
                    cout << "Player '" << receiver << "', you will be taxed $" << giveTax << " for receiving mortgaged property. " << endl;
                }
                cout << "Player '" << receiver << "', do you agree with the above trade? (y/n) ";
                cin >> response; cin.ignore(9999, '\n');
                if (response == 'y') {
                    try {
                        currentp->trade(receiverp, give, receive);
                        // a really patchwork fix, but we're out of time
                        if (giveTax > 0) {
                            parseMsg("mortgaged " + to_string(giveTax) + " " + give, receiverp);
                        }
                        if (receiveTax > 0) {
                            parseMsg("mortgaged " + to_string(receiveTax) + " " + receive, currentp);
                        }
                        game.settleDebt();
                        cout << "You have successfully traded with " << receiver << endl;
                    } catch (const invalid_argument &e) {
                        cout << "Trade failed: " << e.what() << endl;
                    }
                }
                else {
                    cout << "Player '" << receiver << "' denied the request." << endl;
                }

            }

            else if (cmd == "improve"){
                // Format: improve propname choice amount
                // example: improve HH buy 5
                // if no amount specified, assume 1
                string property, choice, samount;
                int amount = 1;
                string line;
                getline(cin, line);
                stringstream ss(line);

                if (!(ss >> property >> choice)) {
                    cout << "Incomplete command, try again." << endl;
                    cout << "Format: improve <property> <buy/sell> <(optional) amount>" << endl;
                    continue;
                }

                if (ss >> samount) {
                    try {
                        amount = stoi(samount);
                    } catch (...) {
                        cout << "Entered a non-integer amount. (" << samount << ")" << endl;
                        continue;
                    }
                    if (amount < 0) {
                        cout << "Entered a negative integer." << endl;
                        continue;
                    }
                }

                if (choice == "sell") {
                    amount = -amount;
                }
                else if (choice != "buy") {
                    cout << choice << " is neither <buy> nor <sell>." << endl;
                    continue;
                }

                try {
                    game.improve(property, amount);
                } catch (const runtime_error &e) {
                    cout << e.what() << endl;
                } catch (const invalid_argument &e) {
                    cout << e.what() << endl;
                }
            }
            else if (cmd == "mortgage"){ //current player attempts to mortgage one of their properties
                string sproperty;
                cin >> sproperty;
                // check if the chosen property can be mortgaged
                if (game.checkOwnership(currentp, sproperty)) {
                    Property *sprop = dynamic_cast<Property*>(game.getStateTiles()[game.findTilePos(sproperty)].get());
                    if (!sprop) {
                        cout << sproperty << " is not a property." << endl;
                        continue;
                    }
                    int imprCount = sprop -> getImprovementCount();
                    int monopolyImprCount = 0;
                    for (auto *p : currentp -> getProperties()) {
                        if (p -> getMonopolyBlock() == sprop -> getMonopolyBlock()) {
                            monopolyImprCount += max(p->getImprovementCount(), 0);
                        }
                    }
                    if (imprCount > 0) {
                        cout << sproperty << " cannot be mortgaged, as it has improvements." << endl;
                        continue;
                    }
                    else if (monopolyImprCount > 0) {
                        cout << sproperty << " cannot be mortgaged, as other properties of monopoly block has improvements." << endl;
                        continue;
                    }
                    else if (imprCount < 0) {
                        cout << sproperty << " cannot be mortgaged, as it is already mortgaged." << endl;
                        continue;
                    }
                    else {
                        game.parseMsg(currentp->mortgage(sproperty));
                        cout << "you have mortgaged '" << sproperty << "'." << endl;
                    }
                }
                else {
                    cout << "You do not own '" << sproperty << "'." << endl;
                }
                cin.ignore(9999, '\n');
            }
            else if (cmd == "unmortgage"){ //current player attempts to unmortgage one of their properties
                string sproperty;
                cin >> sproperty;
                // check if the chosen property can be unmortgaged
                if (game.checkOwnership(currentp, sproperty)) {
                    int imprCount = dynamic_cast<Property*>(game.getStateTiles()[game.findTilePos(sproperty)].get()) -> getImprovementCount();
                    if (imprCount != -1) {
                        cout << sproperty << " cannot be unmortgaged" << endl;
                    }
                    else {
                        game.parseMsg(currentp->unmortgage(sproperty));
                        cout << "you have unmortgaged '" << sproperty << "'." << endl;
                    }
                }
                else {
                    cout << "You do not own '" << sproperty << "'." << endl;
                }
                cin.ignore(9999, '\n');
            }

            else if (cmd == "bankrupt"){ //current player decleares bankruptcy
                // changed bankrupt to handle asset liquidation, transfer of property ownerships and turn advancement
                pair<string, vector<Property*>> results = game.bankrupt();
                if (game.getGameOver()) {
                    cout << game.getCurrentPlayer().getName() << " wins!" << endl;
                    return 0;
                }
                // check if there are properties that needs to be auctioned
                if (results.first == "BANK") {
                    for (auto p : results.second) {
                        auction(p);
                    }
                } else {
                    Player *creditor = game.findPlayer(results.first);
                    for (auto p : results.second) {
                        parseMsg(creditor->receiveProperty(p), creditor);
                    }
                }
                cin.ignore(9999, '\n');
            }
            else if (cmd == "asset"){ //curent player displays their assets
                cout << *currentp << endl;
                cin.ignore(9999, '\n');
            }
            else if (cmd == "all"){ //displays the assets of every player
                const CyclicList<Player> &playerList = game.getStatePlayers();
                auto it = playerList.begin();
                for (int i = 0; i < playerList.size(); ++i, ++it) {
                    cout << *it;
                }
                cin.ignore(9999, '\n');
            }
            else if (cmd == "save"){ //saves current game into a text file
                string filename;
                cin >> filename;
                game.save(filename);
                cout << "You have successfully saved Game into"  << filename << endl;
                cin.ignore(9999, '\n');
            }
            else { // invalid command
                cout << "Invalid command! Please try again."<< endl;
                cin.ignore(9999, '\n');
            }
        }
    }
    // game has ended
    cout << game.getCurrentPlayer() << " wins!" << endl;
}

void parseArgs(int argc, char **argv) {
    vector<string> args(argv, argv+argc);
    int idx = 1;
    while (idx < argc) {
        string tag = args[idx++];
        if (tag == "-load"){
            ifstream infile{ args[idx++] };
            infile >> game;
            load = true;
        } else if (tag == "-testing") {
            testmode = true;
        }
    }
}

void newGame() {
    int numPlayers;
    cout << "Enter the number of players: ";
    while (!(cin >> numPlayers) || numPlayers <= 0){
        cin.clear();
        cin.ignore(9999, '\n');
        cout << "Please enter a valid number of players: ";
    }
    CyclicList<Player> playerList;
    for (int i = 0; i < numPlayers; ++i){
        string playerName;
        char character;
        cout << "Player " << i+1 << ", enter your player name: ";
        cin >> playerName;
        cout << "Choose your character: ";
        cin >> character;
        if (!checkChar(character) && !testmode){
            cout << character << " is not a valid character." << endl;
            cout << "Valid characters: 'R', 'B', 'D', 'P', 'S', '$', 'L', 'H'" << endl;
            cout << "Please choose a valid character: ";
            cin >> character;
        }
        bool isDuplicate = false;
        do {
            isDuplicate = false;
            if (playerList.size() == 0) break;
            int j = 0;
            for (auto it = playerList.begin(); j < playerList.size(); ++j, ++it) {
                if ((*it).getName() == playerName) {
                    cout << "Name already chosen." << endl;
                    cout << "Player " << i+1 << ", enter your player name: ";
                    cin >> playerName;
                    isDuplicate = true;
                }
                if ((*it).getChar() == character) {
                    cout << "Character already chosen." << endl;
                    cout << "Choose your character: ";
                    cin >> character;
                    isDuplicate = true;
                }
            }
            if (playerName == "BANK") {
                cout << "You cannot be the BANK." << endl;
                isDuplicate = true;
            }
        } while (isDuplicate);
        unique_ptr<Player> p = make_unique<Player>(playerName, character, 0, PLAYER_STARTING_MONEY);
        playerList.add(std::move(p));
    }

    //default vector of tiles
    vector<unique_ptr<Tile>> tiles = makeBoard();
    // PropertyManager to accompany it
    vector<unique_ptr<PropertyManager>> managers = makeManagers(tiles);
    // moving controller to first player
    playerList.advance();

    game = Game(std::move(playerList), std::move(tiles), std::move(managers));
}

void parseMsg(string msg, Player *cur) {
    stringstream ss(msg);
    string command;
    ss >> command;
    if (command == "tuition") {
        int cash, percent;
        ss >> cash >> percent;
        cout << "Would you like to pay (a): $" << cash << ", or (b): ";
        cout << percent << "% of your total worth? a/b: ";
        char choice; cin >> choice;
        cin.ignore(9999, '\n');
        while (choice != 'a' && choice != 'b') {
            cout << "Choose a or b." << endl;
            cin >> choice;
            cin.ignore(9999, '\n');
        }
        if (choice == 'a') {
            game.parseMsg("payment " + cur->getName() + " BANK " + to_string(cash));
        } else {
            int cost = cur->getWorth() / 100 * percent;
            game.parseMsg("payment " + cur->getName() + " BANK " + to_string(cost));
        }
        return;
    }
    if (command == "property") {
        string ignore;
        int cost;
        ss >> ignore >> cost;
        cout << "Would you like to (a): auction this property, or (b): pay $";
        cout << cost << " to acquire this property? a/b: ";
        char choice; cin >> choice;
        while (choice != 'a' && choice != 'b') {
            cout << "Choose a or b." << endl;
            cin.ignore(9999, '\n');
            cin >> choice;
        }
        auto &tiles = game.getStateTiles();
        Property *target = dynamic_cast<Property*>(tiles[cur->getPosition()].get());
        if (choice == 'a') {
            auction(target);
        } else {
            game.parseMsg("payment " + cur->getName() + " BANK " + to_string(cost));
            cur->receiveProperty(target);
        }
        return;
    }
    if (command == "mortgaged") {
        int money;
        string propname;
        ss >> money >> propname;
        cout << "'" << cur->getName() << "', would you like to pay (a): $" << money << " to keep " << propname << " mortgaged, or (b): $";
        cout << money + money * (MORTGAGE_RATE/UNMORTGAGE_TAX) << " to unmortgage it? ";
        char choice; cin >> choice;
        while (choice != 'a' && choice != 'b') {
            cout << "Choose a or b." << endl;
            cin >> choice;
            cin.ignore(9999, '\n');
        }
        if (choice == 'a') {
            game.parseMsg("payment " + cur->getName() + " BANK " + to_string(money));
        } else {
            string msg;
            for (auto p : cur->getProperties()) {
                if (p->getName() == propname) {
                    msg = p->unmortgage();
                }
            }
            game.parseMsg(msg);
        }
        return;
    }
}

void auction(Property *prop) {
    // we will make a cyclic list of names as to not interfere with the rest of the game
    CyclicList<string> auctionGroup;
    int price = 0;
    int i = 0;
    const CyclicList<Player> &playerList = game.getStatePlayers();
    for (auto it = playerList.begin(); i < playerList.size(); ++i, ++it) {
        auctionGroup.add(make_unique<string>((*it).getName()));
    }
    auctionGroup.advance();
    while (auctionGroup.size() > 1) {
        cout << "\n" << prop->getName() << " is currently being auctioned." << endl;
        cout << "Auction price: $" << price << "." << endl;
        cout << auctionGroup.getCurrent() << ", please either raise the bid or drop out." << endl;
        cout << "An invalid input or a price that is <= $" << price << " will cause you to drop out." << endl;
        cout << "Your bid: $";
        int newPrice = 0;
        cin >> newPrice;
        if (cin.fail() || newPrice <= price) {
            cin.clear();
            cin.ignore(9999, '\n');
            cout << auctionGroup.getCurrent() << " dropped out." << endl;
            auctionGroup.deleteCurrent();
        } else {
            price = newPrice;
            auctionGroup.advance();
        }
    }
    cout << auctionGroup.getCurrent() << " won " << prop->getName() << " for $" << price << "!" << endl;
    Player *p = game.findPlayer(auctionGroup.getCurrent());
    game.parseMsg("payment " + p->getName() + " BANK " + to_string(price));
    p->receiveProperty(prop);
}

bool isNum(const string &s) {
    for (unsigned char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

bool isOwner(const string &prop, const string &player) {
    auto *p = findProp(prop);
    return p && p->getOwner() == player;
}

Property *findProp(const string &s) {
    int tilePos = game.findTilePos(s);
    return dynamic_cast<Property*>(game.getStateTiles()[tilePos].get());
}

bool isImpro(Property *p) {
    auto *cb = dynamic_cast<Property*>(p);
    return cb && cb -> getImprovementCount() > 0;
}
