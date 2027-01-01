#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpAabbCastCollector {
    virtual void addHit(unsigned int) = 0;
    virtual ~hkpAabbCastCollector() {}
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAabbCastCollector);
    hkpAabbCastCollector();
    hkSimdFloat32 m_earlyOutFraction;
};
