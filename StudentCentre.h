#ifndef STUDENT_CENTRE_H
#define STUDENT_CENTRE_H
#include <vector>
using namespace std;

#include "Tile.h"

class StudentCentre: public Tile {
    vector<int> distances;
    vector<double> probabilities;
public:
    StudentCentre(int position, vector<int> &distances, vector<double> &probabilities, int goToTimsPos, int OSAPpos);
    string onLandMessage(string player) override;
    // also returns a coffee cup with 1% chance. Ignore if at 4 cups.
    string landed(string player) override;
};

#endif