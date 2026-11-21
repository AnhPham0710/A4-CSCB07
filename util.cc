#include "util.h"
#include <random>
#include <stdexcept>
using namespace std;

int diceRoll() {
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dist(1, 6);

    return dist(gen);
}

double uniform(double l, double r) {
    if (l >= r)
        throw new invalid_argument{"lower bound for uniform random is higher than upper bound"};
    random_device rd;
    mt19937 gen(rd());

    uniform_real_distribution<double> dist(l, r);

    return dist(gen);
}