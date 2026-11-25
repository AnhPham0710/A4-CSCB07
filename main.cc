
#include "Game.h"
#include "Observer.h"
#include "BoardDisplay.h"

#include <iostream>
#include <string>


using namespace std;

int main(int argc, char ** argv) {
    if (argc == 3 && argv[1] == "-load"){
        string filename = argv[2];
        //initialize game from file
    }
    else {
        int numPlayers;
        cout << "Enter the number of players: ";
        while (!(cin >> numPlayers) || numPlayers <= 0){
            cin.clear();
            cin.ignore();
            cout << "Please enter a valid number of players: ";
        }
        for (int i = 0; i < numPlayers; ++i){ //will have to add checks here
            PlayerNode *current = nullptr;
            string PlayerName;
            char character;
            cout << "Enter your player name: ";
            cin >> PlayerName;
            cout << "Choose your character: ";
            cin >> character;
            //part below needs fixing: creating a circle linked list of current players
            Player p{PlayerName, character, 0, 1500}; //starting money set to 1500 (i think this should be in ctor of player?)
            PlayerNode pnode{p , null};
            current = &pnode;
        }
        Tiles *tiles = new Tiles [40];
        //initialize tile array
        Game game {PlayerList, bank, tiles};

        while(!(game.getGameOver())){
            string cmd;
            bool turn = true;
            while (turn){
                cin >> cmd;
                if (cmd == "roll"){ 
                    int count = 0;
                    while (!game.getDiceRolled()){
                        if (count != 3){
                            int dice = game.rollDice();
                            (game.getCurrentPlayer()).moveForward(dice);
                            ++count;
                        }
                        else {
                            continue; //placeholder for move to jail
                        }
                    }
                }
                else if (cmd == "next") { //need to add check if dice can still be rolled
                    if (game.getDiceRolled()) {
                        game.nextPlayer();
                        break;
                    }
                    else {
                        cout << "Please roll the dice before using the 'next' command"<< endl;
                    }
                }

                else if (cmd == "trade") {
                }
                
                else if (cmd == "improve"){}
                else if (cmd == "mortgage"){}
                else if (cmd == "bankrupt"){
                    game.bankruptcy(&(game.getCurrentPlayer()));
                    game.nextPlayer();
                    break;
                }
                else if (cmd == "asset"){
                    cout << game.getCurrentPlayer()<< endl;
                }
                else if (cmd == "all"){}
                else if (cmd == "save"){}
                else {
                    cout << "Invalid command! Please try again."<< endl;
                }
            }
        }
    }

}