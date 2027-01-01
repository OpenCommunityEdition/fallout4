#pragma once
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"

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
    class ShapeInterface {
    public:
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(const void *, const hkVector4f &, const void *, const hkTransformf &, hkcdVertex *, hkcdVertex *, hkVector4f *) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static unsigned int isImplicit();
    };
    template <class T>
    struct RayCastShapeInterface : public hkcdGskBase::ShapeInterface, public hkcdGsk::Cache {
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
        // TODO getSupportingVertices: DEPENDENT getSupportingVertices(const DEPENDENT *, const hkVector4f &, const DEPENDENT *, const hkTransformf &, hkcdVertex *, hkcdVertex *, hkVector4f *)
        // TODO _unpackCache: DEPENDENT _unpackCache(const DEPENDENT *, const DEPENDENT *, const DEPENDENT *, hkPadSpu<DEPENDENT> &, hkcdVertex *, hkPadSpu<DEPENDENT> &, hkcdVertex *)
    };
    enum ReduceDimensionResult {
        REDUCE_DIMENSION_OK,
        REDUCE_DIMENSION_PENETRATION,
    };
    typedef void Shape;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void print();
protected:
    hkcdGskBase::NextCase _processEdgeTriangle(hkVector4f * vertexA, hkVector4f * vertexB, unsigned int comingFromEdgeEdge, hkVector4f * supportOut);
    hkcdGskBase::ReduceDimensionResult reduceDimension(hkPadSpu<int> & dimA, hkPadSpu<int> & dimB, hkVector4f & support, bool assumeStaticOjbects);
    static int findClosestTriangleBackup(const hkVector4f & a0, const hkVector4f * tetra, const hkVector4f & oldDots, const hkSimdFloat32 & sign);
    static int findClosestTriangle(const hkVector4f & a0, const hkVector4f * tetra, const hkSimdFloat32 & sign, bool assumeStaticOjbects);
    hkcdGsk::GetClosestPointStatus handlePenetration(const hkcdGskBase::ShapeInterface * shapeInterface, const void * shapeA, const void * shapeB, const hkTransformf & aTb, hkPadSpu<int> & dimA, hkPadSpu<int> & dimB, hkcdGsk::GetClosestPointOutput & output, hkVector4f * supportOut);
    hkcdGskBase::NextCase processEdgeTriangle(hkVector4f * vertexA, hkVector4f * vertexB, unsigned int comingFromEdgeEdge, hkVector4f * supportOut);
    static const hkVector4ComparisonMask::Mask dimToMaskY[4];
    static const hkVector4ComparisonMask::Mask dimToMaskZ[4];
    static const signed char maskToIndex[0];
    static const signed char vertexToEdgeLut[0];
    hkVector4f m_checkTriangleDots;  // 0x0
    hkPadSpu<int> m_lastDimB;  // 0x10
    hkcdVertex m_verticesA[4];  // 0x20
    hkcdVertex m_verticesBinA[4];  // 0x60
    hkVector4f m_support;  // 0xa0
    hkVector4f m_closestPointOnEdgeA;  // 0xb0
};
