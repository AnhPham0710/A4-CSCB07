#include "GoToTims.h"

GoToTims::GoToTims(int position, int timsPosition)
          : Tile{position, "Go To Tim's"}, timsPosition{timsPosition} {}

string GoToTims::onLandMessage(string player) {
    return player + " is very coffee-deprived, and decides to go to Tim's.";
}

string GoToTims::landed(string player) {
    return "move_to " + player + " " + to_string(timsPosition);
}