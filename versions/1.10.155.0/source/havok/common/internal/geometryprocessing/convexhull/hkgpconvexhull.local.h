#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkMatrix4f;
class hkVector4f;
class hkgpConvexHull;
template <int T> class hkMxVector;

namespace `anonymous-namespace' {

struct EdgeCollapseData {
    typedef hkMxVector<4> QuadricErrorMetrics;
    EdgeCollapseData();
    static bool checkMatrixInversion(const hkMatrix4f &, const hkMatrix4f &, const hkSimdFloat32 &);
    static hkSimdFloat32 computeCost(const hkVector4f &, const hkMxVector<4> &);
    void setFromErrorMetrics(hkgpConvexHull *, unsigned int, const hkVector4f *, hkMxVector<4> *, const hkSimdFloat32 &, const hkSimdFloat32 &);
    hkVector4f m_collapsedVertex;  // 0x0
    hkSimdFloat32 m_cost;  // 0x10
};

struct EdgeData {
    EdgeData();
    void addNeighboringVertex(const hkgpConvexHull *, const hkVector4f &, const hkVector4f &);
    void computeCost(const hkgpConvexHull *, const hkVector4f *, unsigned int, const hkSimdFloat32 &);
    hkSimdFloat32 m_dist;  // 0x0
    hkSimdFloat32 m_cost;  // 0x10
};

struct VertexInfo {
    VertexInfo();
    void calculateDeterminant(const hkgpConvexHull *);
    int m_numPlanes;  // 0x0
    int m_planeIndices[3];  // 0x4
    hkSimdFloat32 m_determinant;  // 0x10
    hkSimdFloat32 m_absDeterminant;  // 0x20
};

}  // namespace `anonymous-namespace'
