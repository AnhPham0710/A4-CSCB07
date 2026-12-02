#include "StudentCentre.h"
#include "util.h"
#include "config.h"
#include <stdexcept>

StudentCentre::StudentCentre(
    int position,
    vector<int> &distances,
    vector<double> &probabilities,
    int goToTimsPos,
    int OSAPpos
)
    : Tile{position, "Student Centre"}
    , distances{distances}
    , probabilities{probabilities}
{
    this -> distances.push_back(goToTimsPos - position);
    this -> distances.push_back(OSAPpos - position);
    double sum = 0;
    for (double d : probabilities) {
        sum += d;
    }
    if (abs(sum - 1) > 1e-6) {
        throw invalid_argument("probabilities do not sum to 1");
    }
}

string StudentCentre::onLandMessage(string player) {
    return player + " arrived at the Student Centre"
                  + " for a short break and will now"
                  + " go somewhere else.";
}

string StudentCentre::landed(string player) {
    string message = "";
    // maybe get tims cup
    double rand = uniform(0, 1);
    if (rand < TIMS_CUP_CHANCE) message += "timscup " + player + " ";

    // now regular behaviour
    rand = uniform(0, 1);
    for (size_t i = 0; i < probabilities.size(); ++i) {
        if (rand >= probabilities[i]) {
            rand -= probabilities[i];
        } else {
            message += "move " + player + " "
                        + to_string(distances[i]);
            return message;
        }
    }
    // shouldn't be reachable, but a sanity check nonetheless
    throw logic_error("uncaught probability error");
}