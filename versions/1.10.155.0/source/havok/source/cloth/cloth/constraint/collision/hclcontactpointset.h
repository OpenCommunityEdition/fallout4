#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hclSimClothInstance;
class hkBool;

class hclContactPointSet {
public:
    struct ContactPoint {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ContactPoint);
        hkVector4f m_contactPoint;  // 0x0
        hkVector4f m_contactNormal;  // 0x10
        hkVector4f m_contactVelocity;  // 0x20
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclContactPointSet);
    hclContactPointSet() : m_contactPoints(0), m_particleIndices(0), m_numContactPoints(0) {}
    void apply(hclSimClothInstance *, float) const;
    hclContactPointSet::ContactPoint * m_contactPoints;  // 0x0
    unsigned short * m_particleIndices;  // 0x8
    hkBool * m_contactEnabled;  // 0x10
    hkBool * m_particlePinched;  // 0x18
    signed char * m_contactPinchPriority;  // 0x20
    int m_numContactPoints;  // 0x28
};
