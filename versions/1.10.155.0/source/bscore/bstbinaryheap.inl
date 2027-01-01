#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstbinaryheap.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSTBinaryHeap.inl"

namespace InternalBinaryHeapAlg {

template <class T>
struct FindFunctor {
    FindFunctor(const T &arElementToFind) : rElementToFind(arElementToFind) {}
    bool operator()(const T &arElement) const { return arElement == rElementToFind; }

private:
    FindFunctor<T> &operator=(const FindFunctor<T> &);

    const T &rElementToFind;
};

}  // namespace InternalBinaryHeapAlg

template <class T, class Compare, class Allocator>
BSTBinaryHeap<T, Compare, Allocator>::BSTBinaryHeap(unsigned int aiReserveSize) : HeapArray(aiReserveSize) {}

template <class T, class Compare, class Allocator>
BSTBinaryHeap<T, Compare, Allocator>::~BSTBinaryHeap() {}

template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PopImpl(T &arElement) {
    if (HeapArray.QEmpty())
        return false;
    arElement = HeapArray[0];
    return PopImpl();
}

template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PopImpl() {
    if (HeapArray.QEmpty())
        return false;
    if (HeapArray.QSize() == 1) {
        HeapArray.RemoveFirst();
    } else {
        HeapArray.Swap(0, HeapArray.QSize() - 1);
        HeapArray.RemoveLast();
        MoveDown(0);
    }
    return true;
}

template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PeekImpl(T &arElement) const {
    if (HeapArray.QEmpty())
        return false;
    arElement = HeapArray[0];
    return true;
}

template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PushImpl(const T &arElement) {
    unsigned int uiIndex = HeapArray.Add(arElement);
    bool bAdded = uiIndex != 0xFFFFFFFF;
    if (bAdded)
        MoveUp(uiIndex);
    return bAdded;
}

template <class T, class Compare, class Allocator>
void BSTBinaryHeap<T, Compare, Allocator>::RemoveImpl(const T &arElement) {
    RemoveAtImpl(InternalBinaryHeapAlg::FindFunctor<T>(arElement));
}

template <class T, class Compare, class Allocator>
template <class Functor>
bool BSTBinaryHeap<T, Compare, Allocator>::RemoveAtImpl(const Functor &arFunctor) {
    bool bRemoved = false;
    for (unsigned int i = 0; i < HeapArray.QSize(); ++i) {
        if (arFunctor(HeapArray[i])) {
            RemoveIndex(i);
            bRemoved = true;
            i = HeapArray.QSize();
        }
    }
    return bRemoved;
}

// Returns how many elements it removed.
template <class T, class Compare, class Allocator>
template <class Functor>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::ConditionalRemoveImpl(const Functor &arFunctor) {
    unsigned int uiRemoved = 0;
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < HeapArray.QSize() && eResult == BSContainer::Continue; ++i) {
        bool bRemove = false;
        eResult = arFunctor(HeapArray[i], bRemove);
        if (bRemove) {
            RemoveIndex(i);
            ++uiRemoved;
        }
    }
    return uiRemoved;
}

template <class T, class Compare, class Allocator>
template <class Functor>
bool BSTBinaryHeap<T, Compare, Allocator>::FindImpl(const Functor &arFunctor) const {
    return FindInHeap(arFunctor) != 0xFFFFFFFF;
}

template <class T, class Compare, class Allocator>
template <class Functor>
bool BSTBinaryHeap<T, Compare, Allocator>::FindImpl(const Functor &arFunctor, T &arElement) const {
    unsigned int uiIndex = FindInHeap(arFunctor);
    bool bFound = uiIndex != 0xFFFFFFFF;
    if (bFound)
        arElement = HeapArray[uiIndex];
    return bFound;
}

template <class T, class Compare, class Allocator>
template <class Functor>
void BSTBinaryHeap<T, Compare, Allocator>::ForEachImpl(const Functor &arFunctor) const {
    HeapArray.ForEach(arFunctor);
}

template <class T, class Compare, class Allocator>
template <class Functor>
void BSTBinaryHeap<T, Compare, Allocator>::ForEachImpl(Functor &arFunctor) const {
    HeapArray.ForEach(arFunctor);
}

template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::AdjustPriorityImpl(const T &arElement) {
    return AdjustPriorityHelper(Find(HeapArray, arElement));
}

template <class T, class Compare, class Allocator>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::QSizeImpl() const {
    return HeapArray.QSize();
}

template <class T, class Compare, class Allocator>
void BSTBinaryHeap<T, Compare, Allocator>::ClearImpl(bool abFreeMemory) {
    HeapArray.Clear(abFreeMemory);
}

template <class T, class Compare, class Allocator>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::MoveUp(unsigned int aiIndex) {
    BSASSERT(314, aiIndex < HeapArray.QSize(), "Index passed to BSTBinaryHeap::MoveUp is out of bounds");
    if (aiIndex == 0)
        return 0;

    // The elements are moved as bytes, so that nothing is constructed or counted.
    __declspec(align(8)) char cElement[sizeof(T)];
    const T &rElement = *reinterpret_cast<const T *>(cElement);
    BSmemcpy(cElement, sizeof(T), &HeapArray[aiIndex], sizeof(T));
    unsigned int uiCurrent = aiIndex;
    while (uiCurrent > 0) {
        unsigned int uiParent = (uiCurrent - 1) / 2;
        if (!Compare::operator()(HeapArray[uiParent], rElement))
            break;
        BSmemcpy(&HeapArray[uiCurrent], sizeof(T), &HeapArray[uiParent], sizeof(T));
        uiCurrent = uiParent;
    }
    if (uiCurrent != aiIndex)
        BSmemcpy(&HeapArray[uiCurrent], sizeof(T), cElement, sizeof(T));
    return uiCurrent;
}

template <class T, class Compare, class Allocator>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::MoveDown(unsigned int aiIndex) {
    BSASSERT(354, aiIndex < HeapArray.QSize(), "Index passed to BSTBinaryHeap::MoveDown is out of bounds");
    if (aiIndex >= HeapArray.QSize() / 2)
        return aiIndex;

    __declspec(align(8)) char cElement[sizeof(T)];
    const T &rElement = *reinterpret_cast<const T *>(cElement);
    BSmemcpy(cElement, sizeof(T), &HeapArray[aiIndex], sizeof(T));
    unsigned int uiCurrent = aiIndex;
    while (uiCurrent < HeapArray.QSize() / 2) {
        unsigned int uiChild = uiCurrent * 2 + 1;
        if (uiChild < HeapArray.QSize() - 1 && Compare::operator()(HeapArray[uiChild], HeapArray[uiChild + 1]))
            ++uiChild;
        if (Compare::operator()(HeapArray[uiChild], rElement))
            break;
        BSmemcpy(&HeapArray[uiCurrent], sizeof(T), &HeapArray[uiChild], sizeof(T));
        uiCurrent = uiChild;
    }
    if (uiCurrent != aiIndex)
        BSmemcpy(&HeapArray[uiCurrent], sizeof(T), cElement, sizeof(T));
    return uiCurrent;
}

template <class T, class Compare, class Allocator>
__forceinline void BSTBinaryHeap<T, Compare, Allocator>::RemoveIndex(unsigned int aiIndex) {
    unsigned int uiLast = HeapArray.QSize() - 1;
    if (aiIndex == uiLast) {
        HeapArray.RemoveLast();
    } else {
        HeapArray.Swap(aiIndex, uiLast);
        HeapArray.RemoveLast();
        MoveDown(aiIndex);
    }
}

template <class T, class Compare, class Allocator>
template <class Functor>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::FindInHeap(const Functor &arFunctor) const {
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < HeapArray.QSize() && uiFound == 0xFFFFFFFF; ++i) {
        if (arFunctor(HeapArray[i]))
            uiFound = i;
    }
    return uiFound;
}

template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::AdjustPriorityHelper(unsigned int auiHeapPosition) {
    if (auiHeapPosition < HeapArray.QSize()) {
        if (MoveUp(auiHeapPosition) == auiHeapPosition)
            MoveDown(auiHeapPosition);
        return true;
    }
    return false;
}
