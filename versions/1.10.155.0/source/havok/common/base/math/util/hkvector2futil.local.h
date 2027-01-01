#pragma once
#include "havok/common/base/container/localarray/hklocalbuffer.h"

class hkVector2f;
template <class T> class hkArrayBase;

namespace hkVector2Util {

namespace `anonymous-namespace' {

struct IndexedLess {
    IndexedLess(const hkArrayBase<hkVector2f> &);
    unsigned int operator()(int, int);
    const hkArrayBase<hkVector2f> & m_a;  // 0x0
};

template <class T>
struct Deque {
    // TODO Deque: DEPENDENT Deque(T)
    // TODO pushBot: DEPENDENT pushBot(T)
    // TODO pushTop: DEPENDENT pushTop(T)
    // TODO popBot: DEPENDENT popBot()
    // TODO popTop: DEPENDENT popTop()
    T bot(T);
    T top(T);
    // TODO get: DEPENDENT get(hkArray<T, hkContainerHeapAllocator> &)
    hkLocalBuffer<T> m_vals;
    T m_bot;
    T m_top;
};

}  // namespace `anonymous-namespace'

}  // namespace hkVector2Util
