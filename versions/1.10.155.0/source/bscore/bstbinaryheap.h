#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"

template <class T>
class GreaterThanOperator {
public:
    bool operator()(const T &arLeft, const T &arRight) const { return arLeft > arRight; }
};

// The heap behind a BSTPriorityQueue. The first element is the one for which Compare(element, other) is never true.
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : private Compare {
protected:
    BSTBinaryHeap(const BSTBinaryHeap<T, Compare, Allocator> &arOther);
    BSTBinaryHeap(unsigned int aiReserveSize);
    ~BSTBinaryHeap();
    const BSTBinaryHeap<T, Compare, Allocator> &operator=(const BSTBinaryHeap<T, Compare, Allocator> &);

    bool PopImpl(T &arElement);
    bool PopImpl();
    bool PeekImpl(T &arElement) const;
    bool PushImpl(const T &arElement);
    void RemoveImpl(const T &arElement);

    template <class Functor>
    bool RemoveAtImpl(const Functor &arFunctor);

    template <class Functor>
    unsigned int ConditionalRemoveImpl(const Functor &arFunctor);

    template <class Functor>
    bool FindImpl(const Functor &arFunctor) const;

    template <class Functor>
    bool FindImpl(const Functor &arFunctor, T &arElement) const;

    template <class Functor>
    void ForEachImpl(const Functor &arFunctor) const;

    template <class Functor>
    void ForEachImpl(Functor &arFunctor) const;

    bool AdjustPriorityImpl(const T &arElement);
    unsigned int QSizeImpl() const;
    void ClearImpl(bool abFreeMemory);

    // Both return the index where the element is afterwards.
    unsigned int MoveUp(unsigned int aiIndex);
    unsigned int MoveDown(unsigned int aiIndex);

private:
    void RemoveIndex(unsigned int aiIndex);

    template <class Functor>
    unsigned int FindInHeap(const Functor &arFunctor) const;

    bool AdjustPriorityHelper(unsigned int auiHeapPosition);

    BSTArray<T, Allocator> HeapArray;
};

template <class T, class Compare>
class BSTDefaultBinaryHeap : public BSTBinaryHeap<T, Compare, BSTArrayHeapAllocator> {
protected:
    BSTDefaultBinaryHeap(unsigned int aiReserveSize) : BSTBinaryHeap<T, Compare, BSTArrayHeapAllocator>(aiReserveSize) {}
};

#include "bscore/bstbinaryheap.inl"
