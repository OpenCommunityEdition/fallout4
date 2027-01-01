#pragma once
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/geometry/internal/types/hkcdvertex.h"

class hkSimdFloat32;
class hkTransformf;
namespace hkcdGsk { struct GetClosestPointOutput; }

class hkcdGskBase {
public:
    enum SupportState {
        SUPPORT_CHANGED,
        DONT_CALL_GET_SUPPORTING_VERTEX_A,
        DONT_CALL_GET_SUPPORTING_VERTEX_B = -1,
    };
    enum NextCase {
        NEXT_IS_POINT_TRIANGLE,
        NEXT_IS_PENETRATION,
        NEXT_IS_EDGE_EDGE,
    };
    enum SupportTypes {
        BUILD_NEG_SUPPORT = -1,
        BUILD_NO_SUPPORT,
        BUILD_POS_SUPPORT,
    };
    struct ShapeInterface {
    public:
        virtual ~ShapeInterface() {}
        virtual void getSupportingVertices(const void *, const hkVector4f &, const void *, const hkTransformf &, hkcdVertex *, hkcdVertex *, hkVector4f *) const = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeInterface);
        static unsigned int isImplicit();
    };
    template <class T>
    struct RayCastShapeInterface : public ShapeInterface, public hkcdGsk::Cache {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RayCastShapeInterface);
        virtual void getSupportingVertices(const void *shapeA, const hkVector4f &directionA, const void *shapeB, const hkTransformf &aTb, hkcdVertex *vertexAinAOut, hkcdVertex *vertexBinBOut, hkVector4f *vertexBinAout) const;
        void _unpackCache(const void *gskCache, const void *shapeA, const void *shapeB, hkPadSpu<int> &dimA, hkcdVertex *verticesOfAinA, hkPadSpu<int> &dimB, hkcdVertex *verticesOfBinB) const;
    };
    enum ReduceDimensionResult {
        REDUCE_DIMENSION_OK,
        REDUCE_DIMENSION_PENETRATION,
    };
    typedef void Shape;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdGskBase);
    void print();
protected:
    NextCase _processEdgeTriangle(hkVector4f *vertexA, hkVector4f *vertexB, unsigned int comingFromEdgeEdge, hkVector4f *supportOut);
    ReduceDimensionResult reduceDimension(hkPadSpu<int> &dimA, hkPadSpu<int> &dimB, hkVector4f &support, bool assumeStaticOjbects);
    static int findClosestTriangleBackup(const hkVector4f &a0, const hkVector4f *tetra, const hkVector4f &oldDots, const hkSimdFloat32 &sign);
    static int findClosestTriangle(const hkVector4f &a0, const hkVector4f *tetra, const hkSimdFloat32 &sign, bool assumeStaticOjbects);
    hkcdGsk::GetClosestPointStatus handlePenetration(const ShapeInterface *shapeInterface, const void *shapeA, const void *shapeB, const hkTransformf &aTb, hkPadSpu<int> &dimA, hkPadSpu<int> &dimB, hkcdGsk::GetClosestPointOutput &output, hkVector4f *supportOut);
    NextCase processEdgeTriangle(hkVector4f *vertexA, hkVector4f *vertexB, unsigned int comingFromEdgeEdge, hkVector4f *supportOut);
    static const hkVector4ComparisonMask::Mask dimToMaskY[4];
    static const hkVector4ComparisonMask::Mask dimToMaskZ[4];
    static const signed char maskToIndex[0];
    static const signed char vertexToEdgeLut[0];
    hkVector4f m_checkTriangleDots;
    hkPadSpu<int> m_lastDimB;
    hkcdVertex m_verticesA[4];
    hkcdVertex m_verticesBinA[4];
    hkVector4f m_support;
    hkVector4f m_closestPointOnEdgeA;
};
