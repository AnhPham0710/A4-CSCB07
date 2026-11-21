#include "ArtsAdmin.h"
#include "util.h"
#include <stdexcept>

ArtsAdmin::ArtsAdmin(int position,
                             vector<int> &money,
                             vector<double> &probabilities)
                            : Tile{position, "Student Centre"}
                            , money{money}
                            , probabilities{probabilities}
{
    double sum = 0;
    for (double d : probabilities) {
        sum += d;
    }
    if (abs(sum - 1) > 1e-6) {
        throw new invalid_argument("probabilities do not sum to 1");
    }
}

string ArtsAdmin::onLandMessage(string player) {
    return player + " arrived at the Arts and Administration building"
                  + " to deal with some academic matters.";
}

string ArtsAdmin::landed(string player) {
    string message = "";
    // maybe get tims cup
    double rand = uniform(0, 1);
    if (rand < TIMS_CUP_CHANCE) message += "timscup " + player + " ";

    // now regular behaviour
    rand = uniform(0, 1);
    for (int i = 0; i < probabilities.size(); ++i) {
        if (rand >= probabilities[i]) {
            rand -= probabilities[i];
        } else {
            message += "payment Bank " + player + " "
                        + to_string(money[i]);
            return message;
        }
    }
    // shouldn't be reachable, but a sanity check nonetheless
    throw new logic_error("uncaught probability error");
}