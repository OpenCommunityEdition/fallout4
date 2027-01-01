#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdFloat32;

struct hkcdManifold4 {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdManifold4);
    hkSimdFloat32 getDistance(int i) const {
        hkSimdFloat32 distance;
        distance.load<1>(&m_distances[i]);
        return distance;
    }
    hkSimdFloat32 getMinimumDistance() const;
    // Takes the points to the other body.
    void flip() {
        hkVector4f distances;
        distances.load<4>(m_distances);
        m_positions[0].addMul(distances.getComponent<0>(), m_normal);
        m_positions[1].addMul(distances.getComponent<1>(), m_normal);
        m_positions[2].addMul(distances.getComponent<2>(), m_normal);
        m_positions[3].addMul(distances.getComponent<3>(), m_normal);
        m_normal.setNeg<4>(m_normal);
    }
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};
