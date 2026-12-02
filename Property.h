#ifndef PROPERTY_H
#define PROPERTY_H

#include "Tile.h"
#include "Subject.h"
using namespace std;

class Property: public Tile, public Subject {
    string owner;
    const int price;
    int improvementCount; // if -1, then this was mortgaged
    int playerOwnCount;

protected:
    void setImprovementCount(int newCount);

public:
    Property(int position, string name,
             int price, string owner = "BANK",
             int improvementCount = 0);
    ~Property();
    // assumes transaction has been made, returns mortgaged if mortgaged,
    // or throws a logic_error if there are improvements present
    string assignOwner(string player);
    string mortgage();
    string unmortgage();
    string getOwner() const;
    virtual int getValue() const;
    int getPrice() const;
    int getImprovementCount() const;
    int getPlayerOwnCount() const;
    void updateOwnCount(int newCount);
    string onLandMessage(string player) override;
    virtual string landed(string player) override;
    virtual string getMonopolyBlock() const = 0;
};

#endif