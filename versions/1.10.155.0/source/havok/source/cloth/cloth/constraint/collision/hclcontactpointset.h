#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hclSimClothInstance;
class hkBool;

class hclContactPointSet {
public:
    struct ContactPoint {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_contactPoint;  // 0x0
        hkVector4f m_contactNormal;  // 0x10
        hkVector4f m_contactVelocity;  // 0x20
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclContactPointSet();
    void apply(hclSimClothInstance *, float) const;
    hclContactPointSet::ContactPoint * m_contactPoints;  // 0x0
    unsigned short * m_particleIndices;  // 0x8
    hkBool * m_contactEnabled;  // 0x10
    hkBool * m_particlePinched;  // 0x18
    signed char * m_contactPinchPriority;  // 0x20
    int m_numContactPoints;  // 0x28
};
