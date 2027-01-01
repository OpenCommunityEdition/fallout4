#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/internal/types/hkcdvertex.h"

class hkVector4f;

class hkpGjkCache {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGjkCache);
    hkpGjkCache();
    void reset();
    void swap(hkVector4f *, int, int);
    hkcdVertex Ra[4];
    hkcdVertex Rb[4];
    int rSize;
};
