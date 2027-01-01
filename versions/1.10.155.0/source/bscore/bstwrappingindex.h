#pragma once
#include "bscore/bscoremath.h"

// Goes once around a ring of Count, from Start on; SetNewStart makes the next round start where this one stopped.
template <class T>
class BSTWrappingIndex {
public:
    BSTWrappingIndex(T aStart, T aCount) : Index(0), Start(aStart), Count(aCount) {}

    // Returns whether there is a next one.
    bool Next(T &arNext) {
        T index = Index.Increment();
        bool bValid = index <= Count;
        if (bValid)
            arNext = (Start - 1 + index) % Count;
        else
            Index.Decrement();
        return bValid;
    }

    void SetNewStart() { Start = Count ? (Start + Index.Get()) % Count : 0; }

    void SetCount(T aCount) {
        Count = aCount;
        if (Start >= aCount)
            Start = 0;
        Index.Set(0);
    }

    T QCount() const { return Count; }
    T QIndex() const { return Index.Get(); }
    void Reset() { Index.Set(0); }

protected:
    BSTAtomicValue<T> Index;
    T Start;
    T Count;
};
