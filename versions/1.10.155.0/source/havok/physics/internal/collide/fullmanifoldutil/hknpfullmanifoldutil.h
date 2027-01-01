#pragma once
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hk4xvector2f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hkbasedefs.h"

class hk4xVector2f;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkVector4fComparison;
struct hknpManifoldUtilVertices;

struct hknpManifoldUtilVertices {
    hkSimdFloat32 getDistance(int index) const;
    void showDebugContactPoints(int numVerticesA4, int numVerticesB4, const hkTransformf &transformA);
    void getVertexWs(int index, hkVector4f &vertexOut) const;
    void set4VerticesAbb(int index, const hk4xVector2f &v);
    void get4VerticesAbb(int index, hk4xVector2f &v);
    hkSimdFloat32 distanceBetweenSqrd(int indexA, int indexB) const;
    unsigned int vertexIsInvalid(int) const;
    int vertexIsValid(int index) const;
    hkVector4f m_normalWs;
    hkVector4f m_uAxisWs;
    hkVector4f m_vAxisWs;
    hkVector4f m_pos0Ws;
    hkSimdFloat32 m_minDistance;
    hkVector4f m_distancesB[5];
    hkVector4fComparison m_isValid[12];
    float m_distancesABB[48];
    hk4xVector2f m_verticesB[5];
    float m_verticesABB_u[48];
    float m_verticesABB_v[48];
    hkDebugOnlyMember<int> m_debugNumContactPoints;
};

struct hknpFullManifoldUtil {
    static int faceFaceIntersect_3D_4(const hkVector4f *, const hkVector4f &, const hkVector4f *, const hkVector4f &, const hkVector4f &, hkVector4f *);
    static void faceFaceIntersect_2D_4(hknpManifoldUtilVertices *verts);
    static void faceFaceIntersect_2D(hknpManifoldUtilVertices *verts, int numVerticesA, int numVerticesB);
    static void build2dVertices(const hkTransformf &aTb, const hkTransformf &wTa, const hkVector4f &gskNormalInAIn, const hkVector4f *const vA, const hkSimdFloat32 &radiusA, const int numVerticesA, const hkVector4f &planeA, const hkVector4f &normalA, const hkVector4f *const vB, const hkSimdFloat32 &radiusB, const int numVerticesB, const hkVector4f &planeB, const hkVector4f &normalB, hknpManifoldUtilVertices *vOut);
    static unsigned int isActive(const hkVector4fComparison *, int);
    static hkSimdFloat32 closestDistanceOf4Points(const float *distances, int i0, int i1, int i2, int i3);
    static void closestDistanceOfActivePoints(const float *distances, int numVerts, const hkVector4fComparison *activePoints, hkSimdFloat32 &distanceOut);
    static int findBestPointToReplace(const hk4xVector2f &, hk4xVector2f &);
    static void transform2D_2(const hkVector4f *, int, const hkVector4f &, const hkVector4f &, const hkVector4f &, hk4xVector2f *);
    static const __m128 QuadRealEdgeEps;
    static const __m128 QuadRealEdgeDistance;
};
