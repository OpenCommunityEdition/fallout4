#pragma once
#include "havok/common/base/container/localarray/hklocalbuffer.h"

class hkVector2f;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

namespace hkVector2Util {

namespace  {

struct IndexedLess {
    IndexedLess(const hkArrayBase<hkVector2f> &);
    unsigned int operator()(int, int);
    const hkArrayBase<hkVector2f> &m_a;
};

template <class T>
struct Deque {
    Deque(T);
    void pushBot(T);
    void pushTop(T);
    void popBot();
    void popTop();
    T bot(T);
    T top(T);
    void get(hkArray<T, hkContainerHeapAllocator> &);
    hkLocalBuffer<T> m_vals;
    T m_bot;
    T m_top;
};

}  // namespace

}  // namespace hkVector2Util
