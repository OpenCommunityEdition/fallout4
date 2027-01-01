#pragma once
#include "bssystem/bstsmartpointer.h"

// Does something to an object when an event comes. Derived classes say what, in executeHandler.
template <class T, class U>
class IHandlerFunctor : public BSIntrusiveRefCounted {
public:
    IHandlerFunctor() {}
    virtual ~IHandlerFunctor() {}

    bool operator()(T &arObject, const U &arEvent) { return executeHandler(arObject, arEvent); }

protected:
    virtual bool executeHandler(T &arObject, const U &arEvent) = 0;

private:
    IHandlerFunctor(const IHandlerFunctor<T, U> &);
    IHandlerFunctor<T, U> &operator=(IHandlerFunctor<T, U> &);
};
