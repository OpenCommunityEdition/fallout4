#pragma once
#include "bscore/bscoremath.h"

template <class T>
class BSTWrappingIndex {
    // TODO BSTWrappingIndex: DEPENDENT BSTWrappingIndex(T, T)
    // TODO Next: DEPENDENT Next(T &)
    // TODO SetNewStart: DEPENDENT SetNewStart()
    // TODO SetCount: DEPENDENT SetCount(T)
public:
    T QCount() const;
    T QIndex() const;
    // TODO Reset: DEPENDENT Reset()
protected:
    BSTAtomicValue<T> Index;
    T Start;
    T Count;
};
