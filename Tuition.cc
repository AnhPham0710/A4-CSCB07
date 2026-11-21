#include "Tuition.h"

Tuition::Tuition(int position, int tuitionAmount, int tuitionPercent)
                : Tile{position, "Tuition"}
                , tuitionAmount{tuitionAmount}
                , tuitionPercent{tuitionPercent} {}

string Tuition::onLandMessage(string player) {
    return player + " needs to pay their tuition for this semester.";
}

string Tuition::landed(string player) {
    return "tuition " + to_string(tuitionAmount) + " " + to_string(tuitionPercent);
}