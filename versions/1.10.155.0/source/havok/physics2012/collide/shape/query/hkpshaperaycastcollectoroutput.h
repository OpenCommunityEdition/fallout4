#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;

struct hkpShapeRayCastCollectorOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeRayCastCollectorOutput);
    hkpShapeRayCastCollectorOutput();
    hkBool hasHit() const;
    void reset();
    hkVector4f m_normal;
    float m_hitFraction;
    int m_extraInfo;
    int m_pad[2];
};
