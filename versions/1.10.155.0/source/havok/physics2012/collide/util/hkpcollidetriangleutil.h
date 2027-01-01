#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTransformf;

struct hkpFeatureOutput {
    typedef unsigned short VertexId;
    unsigned char numFeatures;
    unsigned short featureIds[3];
};

class hkpCollideTriangleUtil {
public:
    enum ClosestPointTriangleStatus {
        HIT_TRIANGLE_FACE,
        HIT_TRIANGLE_EDGE,
    };
    struct ClosestPointTriangleCache {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ClosestPointTriangleCache);
        float m_QQ;
        float m_RR;
        float m_QR;
        float m_invTriNormal;
    };
    struct ClosestPointTriangleResult {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ClosestPointTriangleResult);
        void calcClosestPoint(const hkVector4f &, hkVector4f &);
        hkVector4f hitDirection;
        float distance;
    };
    struct PointTriangleDistanceCache {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PointTriangleDistanceCache);
        float m_invEdgeLen[3];
        float m_invNormalLen;
        float m_normalLen;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollideTriangleUtil);
    static void calcBarycentricCoordinates(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static void setupClosestPointTriangleCache(const hkVector4f *, ClosestPointTriangleCache &);
    static ClosestPointTriangleStatus closestPointTriangle(const hkVector4f &, const hkVector4f *, const ClosestPointTriangleCache &, ClosestPointTriangleResult &, hkpFeatureOutput *);
    static void setupPointTriangleDistanceCache(const hkVector4f *, PointTriangleDistanceCache &);
    static void calcTrianglePlaneDirections(const hkVector4f *, const PointTriangleDistanceCache &, hkTransformf &, hkVector4f &);
    static int getNextModulo3(int);
    static int getPrevModulo3(int);
protected:
    hkpCollideTriangleUtil();
public:
    static const signed char maskToIndex[0];
    static const signed char vertexToEdgeLut[0];
};
