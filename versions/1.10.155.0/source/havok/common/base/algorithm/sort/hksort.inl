#pragma once

template <class T, class L>
inline void hkAlgorithm::insertionSort(T *pArr, int iSize, L cmpLess) {
    for (int i = 0; i < iSize; ++i) {
        T t = pArr[i];
        int j;
        for (j = i; j > 0 && cmpLess(t, pArr[j - 1]); --j) {
            pArr[j] = pArr[j - 1];
        }
        pArr[j] = t;
    }
}

template <class T, class L>
void hkAlgorithm::quickSortRecursive(T *pArr, int d, int h, L cmpLess) {
begin:
    int i = h;
    int j = d;
    __declspec(align(16)) T t;
    t = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], t)) {
            j++;
        }
        while (cmpLess(t, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                T &x = pArr[i];
                T &y = pArr[j];
                swap(x, y);
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        // The upper half does not need a recursion.
        d = j;
        goto begin;
    }
}

template <class T, class L>
inline void hkAlgorithm::quickSort(T *pArr, int iSize, L cmpLess) {
    if (iSize > 1) {
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
    }
}

// The larger part waits on a stack of our own, so that 64 places are enough for any number of elements.
template <class T, class L>
__forceinline void hkAlgorithm::_explicitStackQuickSort(T *pArr, int iSize, L cmpLess) {
    if (iSize > 1) {
        T *lows[64];
        T *highs[64];
        int depth = 0;
        lows[0] = pArr;
        highs[0] = pArr + iSize - 1;
        do {
            T *low = lows[depth];
            T *high = highs[depth];
            for (;;) {
                T *j = low;
                T *i = high;
                T t = low[(high - low) >> 1];
                do {
                    while (cmpLess(*j, t)) {
                        j++;
                    }
                    while (cmpLess(t, *i)) {
                        i--;
                    }
                    if (i >= j) {
                        if (i != j) {
                            swap(*i, *j);
                        }
                        i--;
                        j++;
                    }
                } while (j <= i);

                if (low < i) {
                    if (j < high) {
                        if (high - j > i - low) {
                            lows[depth] = j;
                            highs[depth] = high;
                            depth++;
                            high = i;
                        } else {
                            lows[depth] = low;
                            highs[depth] = i;
                            depth++;
                            low = j;
                        }
                    } else {
                        high = i;
                    }
                } else if (j < high) {
                    low = j;
                } else {
                    break;
                }
            }
        } while (--depth >= 0);
    }
}

template <class T, class L>
inline void hkAlgorithm::explicitStackQuickSort(T *pArr, int iSize, L cmpLess) {
    _explicitStackQuickSort(pArr, iSize, cmpLess);
}

template <class T, class L>
inline void hkAlgorithm::bubbleSort(T *pArr, int iSize, L cmpLess) {
    bool swapped = true;
    for (int pass = 1; pass < iSize && swapped; ++pass) {
        swapped = false;
        for (int i = 0; i < iSize - pass; ++i) {
            if (cmpLess(pArr[i + 1], pArr[i])) {
                swap(pArr[i], pArr[i + 1]);
                swapped = true;
            }
        }
    }
}
