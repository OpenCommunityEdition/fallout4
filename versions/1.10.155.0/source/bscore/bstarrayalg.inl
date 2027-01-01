#pragma once
#include "bscore/bstarrayalg.h"

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMax);
}

// Functors that sort return less than 0, 0 or more than 0, as strcmp does.
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T &arP0, const T &arP1) const {
        int iret = 0;
        if (arP0 > arP1)
            iret = 1;
        else if (arP1 > arP0)
            iret = -1;
        return iret;
    }
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator> &arArray, const Functor &arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex) {
    unsigned int ileft = aiLowIndex;
    unsigned int iright = aiHighIndex;
    const T &pivot = arArray[aiLowIndex];

    while (ileft < iright) {
        while (ileft < iright && arFunctor(arArray[iright], pivot) > 0)
            --iright;

        while (ileft < iright && arFunctor(arArray[ileft], pivot) <= 0)
            ++ileft;

        if (ileft < iright)
            arArray.Swap(ileft, iright);
    }

    arArray.Swap(aiLowIndex, iright);
    return iright;
}

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator> &arArray, const Functor &arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex) {
    if (aiLowIndex < aiHighIndex) {
        unsigned int pivotPosition = ArrayPartitionRecursive(arArray, arFunctor, aiLowIndex, aiHighIndex);

        if (pivotPosition != 0)
            ArrayQuickSortRecursive(arArray, arFunctor, aiLowIndex, pivotPosition - 1);

        if (pivotPosition < arArray.QSize() - 1)
            ArrayQuickSortRecursive(arArray, arFunctor, pivotPosition + 1, aiHighIndex);
    }
}

template <class T, class Functor, class Allocator>
void QuickSort(BSTArray<T, Allocator> &arArray, const Functor &arFunctor) {
    if (arArray.QSize() > 1)
        ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.QSize() - 1);
}

template <class T, class Allocator>
void QuickSort(BSTArray<T, Allocator> &arArray) {
    QuickSort(arArray, ArrayQuickSortFunctor<T>());
}

// Moves the item at auiStart down the heap to its place.
template <class T, class Functor, class Allocator>
void ArrayBuildHeap(BSTArray<T, Allocator> &arArray, unsigned int auiStart, unsigned int auiEnd, const Functor &arFunctor) {
    unsigned int uiparentIndex = auiStart;
    unsigned int uichildIndex = auiStart * 2 + 1;
    T start = arArray[auiStart];
    while (uichildIndex < auiEnd) {
        if (uichildIndex + 1 < auiEnd && arFunctor(arArray[uichildIndex], arArray[uichildIndex + 1]) < 0)
            ++uichildIndex;

        if (arFunctor(arArray[uichildIndex], start) < 0)
            break;

        arArray[uiparentIndex] = arArray[uichildIndex];
        uiparentIndex = uichildIndex;
        uichildIndex = uichildIndex * 2 + 1;
    }
    arArray[uiparentIndex] = start;
}

template <class T, class Functor, class Allocator>
void HeapSort(BSTArray<T, Allocator> &arArray, const Functor &arFunctor) {
    if (arArray.QSize() > 1) {
        for (int i = (arArray.QSize() >> 1) - 1; i >= 0; --i)
            ArrayBuildHeap(arArray, i, arArray.QSize(), arFunctor);

        for (int i = arArray.QSize() - 1; i > 0; --i) {
            arArray.Swap(0, i);
            ArrayBuildHeap(arArray, 0, i, arFunctor);
        }
    }
}

template <class T, class Allocator>
void HeapSort(BSTArray<T, Allocator> &arArray) {
    HeapSort(arArray, ArrayQuickSortFunctor<T>());
}

template <class T, class Functor, class Allocator>
bool IsSorted(const BSTArray<T, Allocator> &arArray, const Functor &arFunctor) {
    bool bsorted = true;
    if (arArray.QSize() > 1) {
        for (unsigned int i = 0; i < arArray.QSize() - 1 && bsorted; ++i)
            bsorted = arFunctor(arArray[i], arArray[i + 1]) <= 0;
    }
    return bsorted;
}

template <class T, class Allocator>
bool IsSorted(const BSTArray<T, Allocator> &arArray) {
    return IsSorted(arArray, ArrayQuickSortFunctor<T>());
}

// The place of a value in a sorted array: where it is, or where it has to be inserted.
template <class T, class Functor, class Allocator, class T2>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor,
                                         bool &arbFoundExact) {
    unsigned int uireturnValue = 0xFFFFFFFF;
    arbFoundExact = false;

    if (arArray.QEmpty()) {
        uireturnValue = 0;
    } else {
        int ifront = 0;
        int iback = arArray.QSize() - 1;
        while (ifront <= iback && uireturnValue == 0xFFFFFFFF) {
            int imid = ((iback - ifront) >> 1) + ifront;
            int icompare = arFunctor(arValue, arArray[imid]);
            if (icompare > 0) {
                ifront = imid + 1;
            } else if (icompare < 0) {
                iback = imid - 1;
            } else {
                uireturnValue = imid;
                arbFoundExact = true;
            }
        }

        if (uireturnValue == 0xFFFFFFFF)
            uireturnValue = ifront;
    }

    return uireturnValue;
}

template <class T, class Functor, class Allocator, class T2>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    bool bignore;
    return FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bignore);
}

template <class T, class Allocator>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator> &arArray, const T &arValue) {
    bool bignore;
    return FindFirstGreaterEqualSorted(arArray, arValue, ArrayQuickSortFunctor<T>(), bignore);
}

template <class T, class Functor, class Allocator, class T2>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    unsigned int uifoundIndex = 0xFFFFFFFF;

    if (!arArray.QEmpty()) {
        unsigned int uifront = 0;
        unsigned int uiback = arArray.QSize() - 1;
        while (uifront != uiback) {
            unsigned int uimid = ((uiback - uifront) >> 1) + uifront;
            if (arFunctor(arValue, arArray[uimid]) < 0)
                uiback = uimid > uifront ? uimid - 1 : uifront;
            else
                uifront = uimid + 1;
        }

        if (arFunctor(arValue, arArray[uifront]) < 0)
            uifoundIndex = uifront;
        else if (uifront == arArray.QSize() - 1)
            uifoundIndex = 0xFFFFFFFF;
        else
            uifoundIndex = uifront + 1;
    }

    return uifoundIndex;
}

template <class T, class Allocator>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator> &arArray, const T &arValue) {
    return FindFirstGreaterThanSorted(arArray, arValue, ArrayQuickSortFunctor<T>());
}

template <class T, class Functor, class Allocator>
unsigned int SortedInsert(BSTArray<T, Allocator> &arArray, const T &arValue, const Functor &arFunctor) {
    unsigned int uiindex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor);
    if (uiindex != 0xFFFFFFFF)
        arArray.Insert(uiindex, arValue);
    return uiindex;
}

template <class T, class Allocator>
unsigned int SortedInsert(BSTArray<T, Allocator> &arArray, const T &arValue) {
    return SortedInsert(arArray, arValue, ArrayQuickSortFunctor<T>());
}

// Inserts after the items that are equal.
template <class T, class Functor, class Allocator>
unsigned int SortedInsertLast(BSTArray<T, Allocator> &arArray, const T &aValue, const Functor &aFunctor) {
    unsigned int uiindex = FindFirstGreaterThanSorted(arArray, aValue, aFunctor);
    if (uiindex == 0xFFFFFFFF)
        return arArray.Add(aValue);

    arArray.Insert(uiindex, aValue);
    return uiindex;
}

template <class T, class Functor, class Allocator, class T2>
unsigned int SortedFind(const BSTArray<T, Allocator> &arArray, const T2 &arValue, const Functor &arFunctor) {
    bool bfoundExact = false;
    unsigned int iretIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bfoundExact);
    return bfoundExact ? iretIndex : 0xFFFFFFFF;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator> &arArray, const T &arValue) {
    return SortedFind(arArray, arValue, ArrayQuickSortFunctor<T>());
}

template <class T, class Functor, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator> &arArray, const T &arValue, const Functor &arFunctor) {
    return SortedFind(arArray, arValue, arFunctor) != 0xFFFFFFFF;
}

template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator> &arArray, const T &arValue) {
    return IsInSortedArray(arArray, arValue, ArrayQuickSortFunctor<T>());
}

template <class T, class Allocator>
void ArrayReverse(BSTArray<T, Allocator> &arArray, unsigned int auiStart, unsigned int auiEnd) {
    for (unsigned int i = auiStart, j = auiEnd; i < j; ++i, --j)
        arArray.Swap(i, j);
}

template <class T, class Allocator>
void Reverse(BSTArray<T, Allocator> &arArray) {
    if (arArray.QSize() > 1)
        ArrayReverse(arArray, 0, arArray.QSize() - 1);
}

// Removes an item in a loop from the end to the start: returns the item before it.
template <class T, class Allocator>
BSTArrayIterator<T> ReverseRemoveAt(BSTArray<T, Allocator> &arArray, BSTArrayIterator<T> aWhere) {
    BSTArrayIterator<T> it = arArray.RemoveAt(aWhere);
    if (it != arArray.REnd())
        --it;
    return it;
}

template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator> &arArray) {
    if (arArray.QSize() > 1) {
        for (unsigned int i = arArray.QSize() - 1; i > 0; --i)
            arArray.Swap(i, BSRandom::UnsignedInt(i + 1));
    }
}

template <class T, class Allocator>
T &RandomElement(BSTArray<T, Allocator> &arArray) {
    return arArray[BSRandom::UnsignedInt(arArray.QSize())];
}

template <class T, class Functor, class Allocator, class Allocator2>
bool CompareArrays(const BSTArray<T, Allocator> &arArray, const BSTArray<T, Allocator2> &arOtherArray, const Functor &arFunctor) {
    bool bsame = false;
    unsigned int isize = arArray.QSize();
    if (arOtherArray.QSize() == isize) {
        bsame = true;
        for (unsigned int i = 0; i < isize && bsame; ++i)
            bsame = arFunctor(arArray[i], arOtherArray[i]);
    }
    return bsame;
}

template <class T, class Allocator, class Allocator2>
bool CompareArrays(const BSTArray<T, Allocator> &arArray, const BSTArray<T, Allocator2> &arOtherArray) {
    return CompareArrays(arArray, arOtherArray, ArrayEqualFunctor<T, T>());
}

template <class T, class Functor, class Allocator, class Allocator2>
bool CompareArraysIgnoreOrder(const BSTArray<T, Allocator> &arArray, const BSTArray<T, Allocator2> &arOtherArray,
                              const Functor &arFunctor) {
    bool bsame = false;
    if (arOtherArray.QSize() == arArray.QSize()) {
        bool bfoundAllMatch = true;
        for (unsigned int uiarrayIndex = 0; uiarrayIndex < arArray.QSize() && bfoundAllMatch; ++uiarrayIndex) {
            bool bmatchFoundForIndex = false;
            for (unsigned int uiotherArrayIndex = 0; uiotherArrayIndex < arOtherArray.QSize() && !bmatchFoundForIndex; ++uiotherArrayIndex)
                bmatchFoundForIndex = arFunctor(arArray[uiarrayIndex], arOtherArray[uiotherArrayIndex]);
            bfoundAllMatch = bmatchFoundForIndex;
        }
        bsame = bfoundAllMatch;
    }
    return bsame;
}

template <class T, class Allocator, class Allocator2>
bool CompareArraysIgnoreOrder(const BSTArray<T, Allocator> &arArray, const BSTArray<T, Allocator2> &arOtherArray) {
    return CompareArraysIgnoreOrder(arArray, arOtherArray, ArrayEqualFunctor<T, T>());
}
