#pragma once
#include "bscore/bscoretypes.h"

template <class T, class U, template <class, class> class V>
class BSTPriorityQueue : private V<T, U> {
public:
    BSTPriorityQueue(unsigned int aiReserveSize);
    bool Pop();
    // TODO Pop: bool Pop(DEPENDENT &)
    // TODO Peek: bool Peek(DEPENDENT &)
    // TODO Push: bool Push(const DEPENDENT &)
    // TODO Remove: void Remove(const DEPENDENT &)
    // TODO AdjustPriority: bool AdjustPriority(const DEPENDENT &)
    // TODO IsQueued: bool IsQueued(const DEPENDENT &)
    unsigned int QSize() const;
    bool QEmpty() const;
    void Clear(bool abFreeMemory);
};
