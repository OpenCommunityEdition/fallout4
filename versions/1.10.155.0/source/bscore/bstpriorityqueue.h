#pragma once
#include "bscore/bstbinaryheap.h"

// A queue that gives its elements in the order of their priority.
template <class T, class Compare = GreaterThanOperator<T>, template <class, class> class Heap = BSTDefaultBinaryHeap>
class BSTPriorityQueue : private Heap<T, Compare> {
public:
    BSTPriorityQueue(unsigned int aiReserveSize = 0) : Heap<T, Compare>(aiReserveSize) {}

    bool Pop(T &arElement) { return this->PopImpl(arElement); }
    bool Pop() { return this->PopImpl(); }
    bool Peek(T &arElement) const { return this->PeekImpl(arElement); }
    bool Push(const T &arElement) { return this->PushImpl(arElement); }
    void Remove(const T &arElement) { this->RemoveImpl(arElement); }

    // Removes the first element for which the functor returns true.
    template <class Functor>
    bool RemoveAt(const Functor &arFunctor) {
        return this->RemoveAtImpl(arFunctor);
    }

    template <class Functor>
    unsigned int ConditionalRemove(const Functor &arFunctor) {
        return this->ConditionalRemoveImpl(arFunctor);
    }

    template <class Functor>
    bool Find(const Functor &arFunctor) const {
        return this->FindImpl(arFunctor);
    }

    template <class Functor>
    bool Find(const Functor &arFunctor, T &arElement) const {
        return this->FindImpl(arFunctor, arElement);
    }

    template <class Functor>
    void ForEach(const Functor &arFunctor) const {
        this->ForEachImpl(arFunctor);
    }

    template <class Functor>
    void ForEach(Functor &arFunctor) const {
        this->ForEachImpl(arFunctor);
    }

    // To be called when the priority of an element has changed.
    bool AdjustPriority(const T &arElement) { return this->AdjustPriorityImpl(arElement); }

    unsigned int QSize() const { return this->QSizeImpl(); }
    bool QEmpty() const { return this->QSizeImpl() == 0; }
    void Clear(bool abFreeMemory = false) { this->ClearImpl(abFreeMemory); }
};
