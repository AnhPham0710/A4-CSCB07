#include "BoardDisplay.h"
#include "Observer.h"
#include "Game.h"

using namespace std;

BoardDisplay::BoardDisplay (int *positions, int *improvements, const char *symbols): positions{positions}, improvements{improvements}, symbols{symbols} {}

BoardDisplay::~BoardDisplay(){}


void BoardDisplay::notify(){}


void BoardDisplay::draw(){}

