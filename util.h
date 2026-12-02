#ifndef UTIL_H
#define UTIL_H

#include <memory>
#include <vector>
#include "Tile.h"
#include "PropertyManager.h"

int diceRoll();

double uniform(double l, double r);

vector<string> drawLogo();

vector<unique_ptr<Tile>> makeBoard();

vector<unique_ptr<PropertyManager>> makeManagers(const vector<unique_ptr<Tile>> &board);

bool checkChar (const char &character);

#endif