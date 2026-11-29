
#include "Game.h"
#include "util.h"

#include <exception>
#include <iostream>
#include <string>
#include <fstream>
#include <memory>


using namespace std;

int main(int argc, char ** argv) {
    try {
    Game game;
    if (argc == 3){
        string load = argv[1];
        if (load == "-load"){
            string line, filename, infile;
            filename = argv[2];
            cin >> filename;
            getline(cin, line ); // throw away rest of line.
            {
                ifstream infile{ filename };
                    infile >> game;
            }
        }
    }
    else {
        int numPlayers;
        cout << "Enter the number of players: ";
        while (!(cin >> numPlayers) || numPlayers <= 0){
            cin.clear();
            cin.ignore();
            cout << "Please enter a valid number of players: ";
        }
        CyclicList<Player> playerList; // need default ctor
        for (int i = 0; i < numPlayers; ++i){ //will have to add checks here
            string playerName;
            char character;
            cout << "Enter your player name: ";
            cin >> playerName;
            cout << "Choose your character: ";
            cin >> character;
            unique_ptr<Player> p { new Player {playerName, character, 0, 1500} };
            playerList.add(std::move(p));
        }

        //default vector of tiles
        vector<unique_ptr<Tile>> tiles = makeBoard();

        Game game{std::move(playerList), std::move(tiles)};
    }
    while(!(game.getGameOver())){
        string cmd;
        bool turn = true;
        while (turn){
            Player *currentp = &(game.getCurrentPlayer());
            cin >> cmd;
            if (cin.fail() || cmd == "quit" ) break; // Game ends when EOF or command quit
            else if (cmd == "roll" ){
                int count = 0;
                if (game.getCanEndTurn() == false){ // need to fix
                    if (count < 3){  //if doubles is rolled 3 times, move to jail
                        game.rollDice();
                        ++count;
                    }
                    else {
                        continue; //placeholder for move to jail
                    }
                }
            }
            else if (cmd == "next") { //current player declearing the end of their turn
                if (game.getCanEndTurn()) {
                    game.nextPlayer();
                    break;
                }
                else {
                    cout << "Please roll the dice before using the 'next' command"<< endl;
                }
            }

            else if (cmd == "trade") { //current player initiates a trade
                string receiver;
                string give;
                string receive;
                cin >> receiver;
                cin >> give;
                cin >> receive;
                Player *receiverp = game.findPlayer(receiver);
                if (receiverp == nullptr){
                    cout << "The player you are trying to trade with does not exist." << endl;
                }
                else {
                    currentp->trade(receiverp, give, receive);
                    cout << "You have successfully traded with " << receiver << endl;
                }

            }

            else if (cmd == "improve"){
                string property;
                string choice;
                cin >> property;
                cin >> choice;
            }
            else if (cmd == "mortgage"){ //current player attempts to mortgage one of their properties
                string sproperty;
                cin >> sproperty;
                currentp->mortgage(sproperty);
            }
            else if (cmd == "unmortgage"){ //current player attempts to unmortgage one of their properties
                string sproperty;
                cin >> sproperty;
                currentp->unmortgage(sproperty);
            }
            else if (cmd == "bankrupt"){ //current player decleares bankruptcy
                game.bankruptcy(currentp);
                game.nextPlayer();
                break;
            }
            else if (cmd == "asset"){ //curent player displays their assets
                cout << *currentp << endl;
            }
            else if (cmd == "all"){ //displays the assets of every player
                cout << *currentp << endl;
            }
            else if (cmd == "save"){ //saves current game into a text file
                string filename;
                cin >> filename;
                //game.save(filename); will add
            }
            else { // invalid command
                cout << "Invalid command! Please try again."<< endl;
            }
        }
    }
    // game has ended
    cout << game.getCurrentPlayer() << " wins!" << endl;
    } catch (logic_error &e) {
        cerr << e.what() << endl;
    }
}

