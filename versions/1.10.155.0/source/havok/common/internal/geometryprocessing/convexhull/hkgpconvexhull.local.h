#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkMatrix4f;
class hkVector4f;
class hkgpConvexHull;
template <int N> class hkMxVector;

namespace  {

struct EdgeCollapseData {
    typedef hkMxVector<4> QuadricErrorMetrics;
    EdgeCollapseData();
    static bool checkMatrixInversion(const hkMatrix4f &, const hkMatrix4f &, const hkSimdFloat32 &);
    static hkSimdFloat32 computeCost(const hkVector4f &, const hkMxVector<4> &);
    void setFromErrorMetrics(hkgpConvexHull *, unsigned int, const hkVector4f *, hkMxVector<4> *, const hkSimdFloat32 &, const hkSimdFloat32 &);
    hkVector4f m_collapsedVertex;
    hkSimdFloat32 m_cost;
};

struct EdgeData {
    EdgeData();
    void addNeighboringVertex(const hkgpConvexHull *, const hkVector4f &, const hkVector4f &);
    void computeCost(const hkgpConvexHull *, const hkVector4f *, unsigned int, const hkSimdFloat32 &);
    hkSimdFloat32 m_dist;
    hkSimdFloat32 m_cost;
};

struct VertexInfo {
    VertexInfo();
    void calculateDeterminant(const hkgpConvexHull *);
    int m_numPlanes;
    int m_planeIndices[3];
    hkSimdFloat32 m_determinant;
    hkSimdFloat32 m_absDeterminant;
};

}  // namespace
