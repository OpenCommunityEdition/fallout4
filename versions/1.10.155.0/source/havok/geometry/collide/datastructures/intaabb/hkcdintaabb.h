#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkcdIntAabb;

struct hkcdIntAabb {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdIntAabb);
    void setEmpty();
    void includePoint(const hkIntVector &point);
    void expandBy(int expansion);
    unsigned int containsPoint(const hkIntVector &) const;
    void setIntersection(const hkcdIntAabb &, const hkcdIntAabb &);
    bool isEmpty() const;
    hkIntVector m_min;
    hkIntVector m_max;
};

#include "havok/geometry/collide/datastructures/intaabb/hkcdintaabb.inl"
