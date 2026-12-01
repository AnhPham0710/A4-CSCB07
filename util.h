#ifndef UTIL_H
#define UTIL_H

#include <memory>
#include <vector>
#include "Tile.h"
#include "PropertyManager.h"

inline constexpr int MAX_TIM_CUP_AMOUNT = 4; // default: 4
inline constexpr double TIMS_CUP_CHANCE = 0.01; // default: 0.01
inline constexpr double MORTGAGE_RATE = 0.5;
inline constexpr double UNMORTGAGE_TAX = 0.1;

int diceRoll();

double uniform(double l, double r);

vector<string> drawLogo();

vector<unique_ptr<Tile>> makeBoard();

vector<unique_ptr<PropertyManager>> makeManagers(const vector<unique_ptr<Tile>> &board);

bool checkChar (const char &character);

#endif