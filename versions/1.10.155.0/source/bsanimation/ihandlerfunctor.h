#pragma once
#include "bssystem/bstsmartpointer.h"

template <class T, class U> class IHandlerFunctor;

template <class T, class U>
class IHandlerFunctor : public BSIntrusiveRefCounted {
    // TODO ~IHandlerFunctor: DEPENDENT ~IHandlerFunctor()
    // TODO executeHandler: DEPENDENT executeHandler(T &, const U &)
    // TODO IHandlerFunctor: DEPENDENT IHandlerFunctor(const IHandlerFunctor<T, U> &)
    // TODO IHandlerFunctor: DEPENDENT IHandlerFunctor()
    // TODO operator(): DEPENDENT operator()(T &, const U &)
    IHandlerFunctor<T, U> & operator=(IHandlerFunctor<T, U> &);
};
