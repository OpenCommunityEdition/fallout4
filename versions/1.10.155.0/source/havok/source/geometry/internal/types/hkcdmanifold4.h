#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSimdFloat32;

struct hkcdManifold4 {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSimdFloat32 getDistance(int i) const;
    hkSimdFloat32 getMinimumDistance() const;
    void flip();
    int m_numPoints;  // 0x0
    float m_minimumDistance;  // 0x4
    hkVector4f m_normal;  // 0x10
    hkVector4f m_weldNormal;  // 0x20
    float m_distances[4];  // 0x30
    hkVector4f m_positions[4];  // 0x40
};
