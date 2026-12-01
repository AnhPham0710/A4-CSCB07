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
    // rest of big 5
    CyclicList(CyclicList &&) = default;
    CyclicList &operator=(CyclicList &&);
    CyclicList(const CyclicList &) = delete;
    CyclicList &operator=(const CyclicList &) = delete;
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





// templates must be defined fully in the header file
#include <stdexcept>

template<typename T>
CyclicList<T>::Node::Node(unique_ptr<T> elem)
    : elem{std::move(elem)}, next{nullptr}, prev{nullptr} {}

template<typename T>
CyclicList<T>::CyclicList()
    : current{nullptr}
    , length{0} {}

template<typename T>
CyclicList<T>::CyclicList(unique_ptr<T> elem)
    : current{make_shared<Node>(std::move(elem))}
    , length{1}
{
    current->next = current;
    current->prev = current.get();
}

// this should theoretically break the chain and free everything
template<typename T>
CyclicList<T>::~CyclicList() {
    if (current) {
        current->next = nullptr;
    }
}

template<typename T>
CyclicList<T> &CyclicList<T>::operator=(CyclicList<T> &&other) {
    length = other.length;
    current = other.current;
    other.current = nullptr;
    other.length = 0;
    return *this;
}

template<typename T>
void CyclicList<T>::add(unique_ptr<T> elem) {
    auto temp = make_shared<Node>(std::move(elem));
    // on first initialization
    if (length == 0) {
        length = 1;
        current = temp;
        current->next = temp;
        current->prev = temp.get();
        return;
    }

    // temporarily store next node for readability
    auto n = current->next;
    temp->next = n;
    n->prev = temp.get();
    current->next = temp;
    temp->prev = current.get();
    current = current->next;
    ++length;
}

template<typename T>
void CyclicList<T>::deleteCurrent() {
    if (length == 0) throw logic_error("Must call add() once on a default-initialized CyclicList.");
    if (length == 1) throw runtime_error("Cannot delete last element of a CyclicList.");
    // temporarily store previous and next node for readability
    auto p = current->prev;
    auto n = current->next;
    p->next = n;
    n->prev = p;
    current = n;
    --length;
}

template<typename T>
T &CyclicList<T>::getCurrent() const {
    if (length == 0) throw logic_error("Must call add() once on a default-initialized CyclicList.");
    return *current->elem;
}

template<typename T>
void CyclicList<T>::advance() {
    if (length == 0) throw logic_error("Must call add() once on a default-initialized CyclicList.");
    current = current->next;
}

template<typename T>
void CyclicList<T>::retreat() {
    if (length == 0) throw logic_error("Must call add() once on a default-initialized CyclicList.");
    current = current->prev;
}

template<typename T>
int CyclicList<T>::size() const {
    return length;
}

template<typename T>
CyclicList<T>::Iterator::Iterator(Node *n)
    : n{n} {}

template<typename T>
T &CyclicList<T>::Iterator::operator*() const {
    return *n->elem;
}

template<typename T>
CyclicList<T>::Iterator &CyclicList<T>::Iterator::operator++() {
    n = n->next.get();
    return *this;
}

template<typename T>
bool CyclicList<T>::Iterator::operator==(const Iterator &other) const {
    return n == other.n;
}

template<typename T>
bool CyclicList<T>::Iterator::operator!=(const Iterator &other) const {
    return n != other.n;
}

template<typename T>
CyclicList<T>::Iterator CyclicList<T>::begin() const {
    if (length == 0) throw logic_error("Must call add() once on a default-initialized CyclicList.");
    return Iterator(current.get());
}


#endif