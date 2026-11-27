#ifndef PROPERTY_MANAGER_H
#define PROPERTY_MANAGER_H

#include "Observer.h"
#include "Property.h"
#include <vector>

using namespace std;

class PropertyManager: public Observer {
    const string monopolyBlock;
    vector<Property*> properties;

public:
    explicit PropertyManager(string monopolyBlock);
    ~PropertyManager();
    void add(Property *prop);
    void notify();
};

#endif