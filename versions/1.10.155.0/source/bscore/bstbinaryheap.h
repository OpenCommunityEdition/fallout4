#pragma once
#include "bscore/bstarray.h"

class BSTArrayHeapAllocator;
template <class T, class U, class V> class BSTBinaryHeap;

template <class T>
class GreaterThanOperator {
    // TODO operator(): DEPENDENT operator()(const T &, const T &)
};

template <class T, class U, class V>
class BSTBinaryHeap : private DEPENDENT {
protected:
    BSTBinaryHeap(const BSTBinaryHeap<T, U, BSTArrayHeapAllocator> & aiReserveSize);
    BSTBinaryHeap(unsigned int aiReserveSize);
    ~BSTBinaryHeap();
    const BSTBinaryHeap<T, U, BSTArrayHeapAllocator> & operator=(const BSTBinaryHeap<T, U, BSTArrayHeapAllocator> &);
    bool PopImpl();
    // TODO PopImpl: bool PopImpl(DEPENDENT &)
    // TODO PeekImpl: bool PeekImpl(DEPENDENT &)
    // TODO PushImpl: bool PushImpl(const DEPENDENT &)
    // TODO RemoveImpl: void RemoveImpl(const DEPENDENT &)
    // TODO AdjustPriorityImpl: bool AdjustPriorityImpl(const DEPENDENT &)
    unsigned int QSizeImpl() const;
    void ClearImpl(bool abFreeMemory);
    unsigned int MoveDown(unsigned int aiIndex);
    unsigned int MoveUp(unsigned int aiIndex);
private:
    bool AdjustPriorityHelper(unsigned int auiHeapPosition);
    BSTArray<T, BSTArrayHeapAllocator> HeapArray;
};

template <class T, class U>
class BSTDefaultBinaryHeap : public BSTBinaryHeap<T, U, BSTArrayHeapAllocator> {
    // TODO BSTDefaultBinaryHeap: void BSTDefaultBinaryHeap(const DEPENDENT &, unsigned int)
protected:
    BSTDefaultBinaryHeap(unsigned int aiReserveSize);
};
