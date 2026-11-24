#ifndef SUBJECT_H
#define SUBJECT_H
#include "Observer.h"

class Subject {
  inline static constexpr int maxObservers = 16;
  Observer *observers[maxObservers] = {};
  int numObservers = 0;
  public:
    Subject();
    void attach(Observer *o);   
    void detach(Observer *o);
    void notifyObservers() const;
    virtual ~Subject()=0;
};

#endif