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
        Node *prev;

        Node(unique_ptr<T> elem);
    };

    shared_ptr<Node> current;
    int length;

public:
    // A default initialized list, MUST call add() at least once before usage.
    // ALL methods except add() will throw on call before using add() for the first time
    CyclicList();
    // must be constructed with at least 1 player
    CyclicList(unique_ptr<T> elem);
    ~CyclicList();
    // adds a element, making it the new current element
    void add(unique_ptr<T> elem);
    // deletes current element, making the next element current
    // throws a runtime_error if length == 1.
    void deleteCurrent();
    T &getCurrent() const;
    // moves to the next element in the cucle
    void advance();
    // moves to the previous element in the cycle
    void retreat();
    int size() const;

    class Iterator {
        Node *n;
        explicit Iterator(Node *n);
    public:
        T &operator*() const;
        Iterator &operator++();
        bool operator==(const Iterator &other) const;
        bool operator!=(const Iterator &other) const;
        friend class CyclicList;
    };

    Iterator begin() const;
    // no end(), because it's cyclic. This means no for-each loops.
    // to iterate, use a standard for loop using size().
};

#endif