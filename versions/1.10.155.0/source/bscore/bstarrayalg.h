#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"

namespace BSContainer {

// Deletes every item of an array of pointers.
template <class T>
struct ArrayElementDeleter {
    ArrayElementDeleter() {}

    ForEachResult operator()(T *apThing) {
        delete apThing;
        return Continue;
    }
};

template <class T>
struct ArrayDeleteArrayElements {
    ArrayDeleteArrayElements() {}

    ForEachResult operator()(T *apThing) {
        delete[] apThing;
        return Continue;
    }
};

}  // namespace BSContainer

template <class T, class Allocator>
void ClearArray(BSTArray<T *, Allocator> &arArray, bool abFreeMemory) {
    BSContainer::ArrayElementDeleter<T> deleter;
    arArray.ForEach(deleter);
    arArray.Clear(abFreeMemory);
}

template <class T, class Allocator>
void ClearArrayOfArrays(BSTArray<T *, Allocator> &arArray, bool abFreeMemory) {
    BSContainer::ArrayDeleteArrayElements<T> deleter;
    arArray.ForEach(deleter);
    arArray.Clear(abFreeMemory);
}

template <class T, class Allocator>
void AllocateSufficient(BSTArray<T, Allocator> &arArray, unsigned int auiNumToAdd) {
    if (arArray.QSize() + auiNumToAdd > arArray.QAllocSize())
        arArray.SetAllocSize(arArray.QSize() + auiNumToAdd);
}

template <class T, class T2>
struct ArrayEqualFunctor {
    bool operator()(const T &arOne, const T2 &arTwo) const { return arOne == arTwo; }
};

// The functions that look for a value return its index, or 0xFFFFFFFF when the array does not have it.
template <class T, class Functor, class Allocator, class T2>
unsigned int Find(const BSTArray<T, Allocator> &arArray, const T2 &arValue, unsigned int aiStartIndex, const Functor &arFunctor) {
    unsigned int iretIndex = 0xFFFFFFFF;
    unsigned int isize = arArray.QSize();
    for (unsigned int i = aiStartIndex; i < isize && iretIndex == 0xFFFFFFFF; ++i) {
        if (arFunctor(arArray[i], arValue))
            iretIndex = i;
    }
    return iretIndex;
}

template <class T, class Allocator, class T2>
unsigned int Find(const BSTArray<T, Allocator> &arArray, const T2 &arValue, unsigned int aiStartIndex) {
    return Find(arArray, arValue, aiStartIndex, ArrayEqualFunctor<T, T2>());
}

template <class T, class Allocator, class T2>
unsigned int Find(const BSTArray<T, Allocator> &arArray, const T2 &arValue) {
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, T2>());
}

template <class T, class Functor, class Allocator, class T2, int iPageSize>
unsigned int Find(const BSTObjectArena<T, Allocator, iPageSize> &arObjectArena, const T2 &arValue, const Functor &arFunctor) {
    unsigned int iretIndex = 0;
    for (const T &item : arObjectArena) {
        if (arFunctor(item, arValue))
            return iretIndex;
        ++iretIndex;
    }
    return 0xFFFFFFFF;
}

template <class T, class Allocator, class T2, int iPageSize>
unsigned int Find(const BSTObjectArena<T, Allocator, iPageSize> &arArray, const T2 &arValue) {
    return Find(arArray, arValue, ArrayEqualFunctor<T, T2>());
}

template <class T, class T2, class Allocator, int iPageSize, class Functor>
typename BSTObjectArena<T, Allocator, iPageSize>::Iterator FindArenaIterator(const BSTObjectArena<T, Allocator, iPageSize> &arArena,
                                                                            const T2 &arValue, const Functor &arTestFunctor) {
    typename BSTObjectArena<T, Allocator, iPageSize>::Iterator it = arArena.Begin();
    while (it != arArena.End() && !arTestFunctor(*it, arValue))
        ++it;
    return it;
}

template <class T, class Functor, class Allocator, class T2>
unsigned int ReverseFind(const BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    unsigned int iretIndex = 0xFFFFFFFF;
    for (unsigned int ui = arArray.QSize() - 1; ui != 0xFFFFFFFF && iretIndex == 0xFFFFFFFF; --ui) {
        if (arFunctor(arArray[ui], arValue))
            iretIndex = ui;
    }
    return iretIndex;
}

template <class T, class Functor, class Allocator, class T2>
bool IsInArray(const BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    return Find(arArray, arValue, 0, arFunctor) != 0xFFFFFFFF;
}

template <class T, class Allocator, class T2>
bool IsInArray(const BSTArray<T, Allocator> &arArray, const T2 &arValue) {
    return IsInArray(arArray, arValue, ArrayEqualFunctor<T, T2>());
}

template <class T, class Functor, class Allocator, class T2, int iPageSize>
bool IsInObjectArena(const BSTObjectArena<T, Allocator, iPageSize> &arObjectArena, const T2 &arValue, const Functor &arFunctor) {
    for (const T &item : arObjectArena) {
        if (arFunctor(item, arValue))
            return true;
    }
    return false;
}

template <class T, class Allocator, class T2, int iPageSize>
bool IsInObjectArena(const BSTObjectArena<T, Allocator, iPageSize> &arObjectArena, const T2 &arValue) {
    return IsInObjectArena(arObjectArena, arValue, ArrayEqualFunctor<T, T2>());
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator> &arArray, const T &arValue) {
    unsigned int uielementIndex = Find(arArray, arValue);
    if (uielementIndex == 0xFFFFFFFF)
        uielementIndex = arArray.Add(arValue);
    return uielementIndex;
}

template <class T, class Allocator, int iPageSize>
unsigned int AddUnique(BSTObjectArena<T, Allocator, iPageSize> &arObjectArena, const T &arValue) {
    unsigned int uielementIndex = Find(arObjectArena, arValue);
    if (uielementIndex == 0xFFFFFFFF) {
        uielementIndex = arObjectArena.QSize();
        arObjectArena.Add(arValue);
    }
    return uielementIndex;
}

template <class T, class Functor, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator> &arArray, const T &arValue, const Functor &arFunctor) {
    unsigned int uielementIndex = Find(arArray, arValue, 0, arFunctor);
    if (uielementIndex == 0xFFFFFFFF)
        uielementIndex = arArray.Add(arValue);
    return uielementIndex;
}

template <class T, class Functor, class Allocator, int iPageSize>
unsigned int AddUnique(BSTObjectArena<T, Allocator, iPageSize> &arObjectArena, const T &arValue, const Functor &arFunctor) {
    unsigned int uielementIndex = Find(arObjectArena, arValue, arFunctor);
    if (uielementIndex == 0xFFFFFFFF)
        uielementIndex = arObjectArena.Add(arValue);
    return uielementIndex;
}

template <class T, class Functor, class Allocator, class T2>
bool RemoveFirstEqual(BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    unsigned int iindex = Find(arArray, arValue, 0, arFunctor);
    if (iindex != 0xFFFFFFFF)
        arArray.Remove(iindex, 1);
    return iindex != 0xFFFFFFFF;
}

template <class T, class Allocator, class T2>
bool RemoveFirstEqual(BSTArray<T, Allocator> &arArray, const T2 &arValue) {
    return RemoveFirstEqual(arArray, arValue, ArrayEqualFunctor<T, T2>());
}

// Returns how many items it removed.
template <class T, class Functor, class Allocator, class T2>
unsigned int RemoveAllEqual(BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    unsigned int uioriginalSize = arArray.QSize();
    typename BSTArray<T, Allocator>::Iterator it = arArray.begin();
    while (it != arArray.end()) {
        if (arFunctor(*it, arValue))
            it = arArray.RemoveAt(it);
        else
            ++it;
    }
    return uioriginalSize - arArray.QSize();
}

template <class T, class Allocator, class T2>
unsigned int RemoveAllEqual(BSTArray<T, Allocator> &arArray, const T2 &arValue) {
    return RemoveAllEqual(arArray, arValue, ArrayEqualFunctor<T, T2>());
}

template <class T, class Functor, class Allocator, class T2>
bool RemoveFirstEqualFast(BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    unsigned int iindex = Find(arArray, arValue, 0, arFunctor);
    if (iindex != 0xFFFFFFFF)
        arArray.RemoveFast(iindex, 1);
    return iindex != 0xFFFFFFFF;
}

template <class T, class Allocator, class T2>
bool RemoveFirstEqualFast(BSTArray<T, Allocator> &arArray, const T2 &arValue) {
    return RemoveFirstEqualFast(arArray, arValue, ArrayEqualFunctor<T, T2>());
}

#include "bscore/bstarrayalg.inl"
