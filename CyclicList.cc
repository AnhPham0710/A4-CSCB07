#include "CyclicList.h"

template<typename T>
CyclicList<T>::Node::Node(unique_ptr<T> elem)
    : elem{std::move(elem)}, next{nullptr}, prev{nullptr} {}

template<typename T>
CyclicList<T>::CyclicList(unique_ptr<T> elem)
    : current{make_shared<Node>(std::move(elem))}
{
    current->next = current;
    current->prev = current;
}

template<typename T>
void CyclicList<T>::add(unique_ptr<T> elem) {
    auto temp = make_shared<Node>(std::move(elem));
    // temporarily store next node for readability
    auto n = current->next;
    temp->next = n;
    n->prev = temp;
    current->next = temp;
    temp->prev = current;
    current = current->next;
}

template<typename T>
void CyclicList<T>::deleteCurrent() {
    // temporarily store previous and next node for readability
    auto p = current->prev;
    auto n = current->next;
    p->next = n;
    n->prev = p;
    current = n;
}

template<typename T>
T &CyclicList<T>::getCurrent() {
    return *current->elem;
}