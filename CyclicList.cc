#include "CyclicList.h"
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
    current->next = nullptr;
    current = nullptr;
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
    n->prev = temp;
    current->next = temp;
    temp->prev = current;
    current = current->next;
    ++length;
}

template<typename T>
void CyclicList<T>::deleteCurrent() {
    if (length == 0) throw new logic_error("Must call add() once on a default-initialized CyclicList.");
    if (length == 1) throw new runtime_error("Cannot delete last element of a CyclicList.");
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
    if (length == 0) throw new logic_error("Must call add() once on a default-initialized CyclicList.");
    return *current->elem;
}

template<typename T>
void CyclicList<T>::advance() {
    if (length == 0) throw new logic_error("Must call add() once on a default-initialized CyclicList.");
    current = current->next;
}

template<typename T>
void CyclicList<T>::retreat() {
    if (length == 0) throw new logic_error("Must call add() once on a default-initialized CyclicList.");
    current = current->prev;
}

template<typename T>
int CyclicList<T>::size() const {
    if (length == 0) throw new logic_error("Must call add() once on a default-initialized CyclicList.");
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
    n = n->next;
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
    if (length == 0) throw new logic_error("Must call add() once on a default-initialized CyclicList.");
    return Iterator(current.get());
}