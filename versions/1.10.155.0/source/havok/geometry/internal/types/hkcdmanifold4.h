#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdFloat32;

struct hkcdManifold4 {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdManifold4);
    hkSimdFloat32 getDistance(int i) const;
    hkSimdFloat32 getMinimumDistance() const;
    void flip();
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};
