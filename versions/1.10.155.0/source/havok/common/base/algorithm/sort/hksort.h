#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// Sorting without the overhead of the C library. A comparison is an object with operator()(a, b), true if a comes before b.
namespace hkAlgorithm {

template <class T>
inline void swap(T &x, T &y) {
    __declspec(align(16)) T t;
    t = x;
    x = y;
    y = t;
}

template <class T>
inline void swapAlignedReal(T &x, T &y) {
    T t = x;
    x = y;
    y = t;
}

// Turns the order of the bytes around.
inline void swapBytes(void *data, int numBytes) {
    char *begin = static_cast<char *>(data);
    char *end = begin + numBytes - 1;
    const int half = numBytes / 2;
    for (int i = 0; i < half; ++i) {
        swap(*begin++, *end--);
    }
}

template <class T>
class less {
public:
    unsigned int operator()(const T &a, const T &b) { return a < b; }
};

template <class T>
class greater {
public:
    unsigned int operator()(const T &a, const T &b) { return a > b; }
};

template <class T>
class eq {
public:
    unsigned int operator()(const T &a, const T &b) { return a == b; }
};

// The index of the key in a sorted array, or -1.
template <class K, class T, class L>
inline int binarySearch(const K &key, const T *pArr, int iSize, L cmpLess) {
    int low = 0;
    int high = iSize - 1;
    while (low < high) {
        const int mid = (low + high) >> 1;
        if (cmpLess(pArr[mid], key)) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (low == high && !cmpLess(pArr[low], key) && !cmpLess(key, pArr[low])) {
        return low;
    }
    return -1;
}

template <class T, class L>
void insertionSort(T *pArr, int iSize, L cmpLess);

template <class T>
inline void insertionSort(T *pArr, int iSize) {
    insertionSort(pArr, iSize, less<T>());
}

template <class T, class L>
void quickSortRecursive(T *pArr, int d, int h, L cmpLess);

template <class T, class L>
void quickSort(T *pArr, int iSize, L cmpLess);

template <class T>
inline void quickSort(T *pArr, int iSize) {
    quickSort(pArr, iSize, less<T>());
}

template <class T, class L>
void _explicitStackQuickSort(T *pArr, int iSize, L cmpLess);

template <class T, class L>
void explicitStackQuickSort(T *pArr, int iSize, L cmpLess);

template <class T>
inline void explicitStackQuickSort(T *pArr, int iSize) {
    explicitStackQuickSort(pArr, iSize, less<T>());
}

template <class T, class L>
void bubbleSort(T *pArr, int iSize, L cmpLess);

struct ListElement {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ListElement);
    ListElement *next;
};

ListElement *_sortList(ListElement *head);

// Sorts a list by the addresses of its elements. T begins with its pointer to the next one.
template <class T>
inline T *sortList(T *head) {
    return reinterpret_cast<T *>(_sortList(reinterpret_cast<ListElement *>(head)));
}

// Returns how many are left.
template <class T, class E>
inline int removeDuplicatesFromSortedList(T *__restrict pArr, int iSize, E equals) {
    if (iSize == 0) {
        return 0;
    }
    int last = 0;
    for (int i = 1; i < iSize; ++i) {
        if (!equals(pArr[last], pArr[i])) {
            pArr[++last] = pArr[i];
        }
    }
    return last + 1;
}

template <class T>
inline int removeDuplicatesFromSortedList(T *__restrict pArr, int iSize) {
    return removeDuplicatesFromSortedList(pArr, iSize, eq<T>());
}

// Returns the number of elements that both have.
template <class T, class L, class E>
inline int intersectionOfSortedLists(const T *__restrict pArrA, int iSizeA, const T *__restrict pArrB, int iSizeB, T *__restrict pArrOut,
    L cmpLess, E equals) {
    int numOut = 0;
    int b = 0;
    for (int a = 0; a < iSizeA && b < iSizeB;) {
        if (cmpLess(pArrA[a], pArrB[b])) {
            ++a;
        } else {
            if (equals(pArrA[a], pArrB[b])) {
                pArrOut[numOut++] = pArrA[a];
                ++a;
            }
            ++b;
        }
    }
    return numOut;
}

template <class T>
inline int intersectionOfSortedLists(const T *__restrict pArrA, int iSizeA, const T *__restrict pArrB, int iSizeB, T *__restrict pArrOut) {
    return intersectionOfSortedLists(pArrA, iSizeA, pArrB, iSizeB, pArrOut, less<T>(), eq<T>());
}

}  // namespace hkAlgorithm

#include "havok/common/base/algorithm/sort/hksort.inl"
