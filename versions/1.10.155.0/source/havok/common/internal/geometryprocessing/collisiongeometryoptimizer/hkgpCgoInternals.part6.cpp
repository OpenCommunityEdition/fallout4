#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x1419f2370
// hkgpCgoInternal::projectVertex   hkgpcgointernals.cpp:856
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419f2380 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkgpCgo {
public:
    struct Tracker;
    struct Config {
        int m_semantic, m_combinator;
        float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
        float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker* m_tracker;
        int m_solverAccuracy;
        float m_minDistance, m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
};
struct hkgpCgoInternal : hkgpCgo {
    Config m_config;
    bool projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const;
};
// src: PC_PDB_2019 0x1419f2380
bool hkgpCgoInternal::projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const {
    hkSimdFloat32 previousMovement = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 minimumDistance; minimumDistance.setFromFloat(m_config.m_minDistance);
    int iterations = planes.getSize();
    for (int iteration = 0; iteration < iterations; ++iteration) {
        hkVector4f projected = vertex;
        hkVector4fComparison changed; changed.set<hkVector4ComparisonMask::MASK_NONE>();
        for (int i = 0; i < planes.getSize(); ++i) {
            const hkVector4f& plane = planes[i];
            hkSimdFloat32 distance = plane.dot4xyz1(projected);
            hkVector4fComparison below = distance.less(minimumDistance);
            hkVector4f candidate; candidate.setSubMul(projected, plane, distance);
            projected.setSelect(below, candidate, projected);
            changed.setOr(changed, below);
        }
        if (!changed.anyIsSet()) return true;
        hkVector4f displacement; displacement.setSub(vertex, projected);
        hkSimdFloat32 movement = displacement.lengthSquared<3>();
        if (movement.isGreater(previousMovement)) return false;
        previousMovement = movement;
        vertex = projected;
    }
    return false;
}
}   // namespace f4m_1419f2380
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
