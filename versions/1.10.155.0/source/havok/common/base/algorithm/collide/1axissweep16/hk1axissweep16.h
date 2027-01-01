#pragma once
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkPadSpu;

template <class T, class U>
class hk1AxisSweepT {
public:
    struct KeyPair {
        T m_keyA;
        T m_keyB;
    };
    static int collide(const U *, int, typename hk1AxisSweepT<T, U>::KeyPair *, int, hkPadSpu<int> &);
    static int collide(const U *, int, const U *, int, typename hk1AxisSweepT<T, U>::KeyPair *, int, hkPadSpu<int> &);
    static int collidePadding2(const U *, int, typename hk1AxisSweepT<T, U>::KeyPair *, int, hkPadSpu<int> &);
    static int collidePadding2(const U *, int, const U *, int, typename hk1AxisSweepT<T, U>::KeyPair *, int, hkPadSpu<int> &);
    static int collideSIMD(const U *, int, void *, int, typename hk1AxisSweepT<T, U>::KeyPair *, int, hkPadSpu<int> &);
    static int collideSIMD(const U *, int, const U *, int, void *, int, typename hk1AxisSweepT<T, U>::KeyPair *, int, hkPadSpu<int> &);
    static void sortAabbs(U *, int, hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator> &, hkArray<U, hkContainerHeapAllocator> &);
    static void sortAabbs(U *, int);
};
