#include "PropertyManager.h"
#include <map>

using namespace std;

PropertyManager::PropertyManager(string monopolyBlock)
    : monopolyBlock{monopolyBlock} {}

PropertyManager::~PropertyManager() {
    for (auto p: properties) {
        p->detach(this);
    }
}

void PropertyManager::add(Property *prop) {
    prop->attach(this);
    properties.push_back(prop);
}

void PropertyManager::notify() {
    map<string, int> ownership;
    for (auto p : properties) {
        ++ownership[p->getOwner()];
    }
    for (auto p : properties) {
        p->updateOwnCount(ownership[p->getOwner()]);
    }
}