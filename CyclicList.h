#ifndef CYCLIC_LIST_H
#define CYCLIC_LIST_H

#include <memory>

using namespace std;

// A cyclic doubly-linked-list
template<typename T>
class CyclicList {

    struct Node {
        unique_ptr<T> elem;
        shared_ptr<Node> next;
        shared_ptr<Node> prev;

        Node(unique_ptr<T> elem);
    };

    shared_ptr<Node> current;

public:
    // must be constructed with at least 1 player
    CyclicList(unique_ptr<T> elem);
    // adds a <T>, making it the new current <T>
    void add(unique_ptr<T> elem);
    // deletes current <T>, making the next <T> current
    void deleteCurrent();
    T &getCurrent();
};

#endif