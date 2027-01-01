#pragma once
#include "havok/common/base/math/vector/hkintvector.h"

struct hkcdIntAabb;

struct hkcdIntAabb {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setEmpty();
    void includePoint(const hkIntVector &);
    void expandBy(int);
    unsigned int containsPoint(const hkIntVector &) const;
    void setIntersection(const hkcdIntAabb &, const hkcdIntAabb &);
    bool isEmpty() const;
    hkIntVector m_min;  // 0x0
    hkIntVector m_max;  // 0x10
};
