#include "Osap.h"

Osap::Osap(int position, int grant)
          : Tile{position, "Osap"}, osapGrant{grant} {}

string Osap::onLandMessage(string player) {
    return player + " landed on the Osap tile!";
}

string Osap::landed(string player) {
    // house rules could double that
    return "payment BANK "
           + player
           + " "
           + to_string(osapGrant);
}

// called when passing but not landing
int Osap::getGrant() {
    return osapGrant;
}