#pragma once
#include "havok/common/base/algorithm/collide/linesegment/hklinesegmentutil.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdvertex.h"
#include "havok/physics2012/collide/agent/util/gsk/hkpgskstatus.h"

class hkBool;
class hkTransformf;
class hkpConvexShape;
class hkpGskCache;
struct hkResult;

struct hkpGskOut {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGskOut);
    hkVector4f m_normalInA;
    hkVector4f m_pointAinA;
    hkPadSpu<float> m_distance;
};

struct hkpExtendedGskOut : public hkpGskOut {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpExtendedGskOut);
    hkVector4f m_pointBinB;
    hkVector4f m_normalInWorld;
    hkVector4f m_unweldedNormalInWorld;
};

class hkpGsk {
public:
    enum NextCase {
        NEXT_IS_BREAK,
        NEXT_IS_PENETRATION,
        NEXT_IS_EDGE_EDGE,
    };
    enum SupportState {
        SUPPORT_CHANGED,
        DONT_CALL_GET_SUPPORTING_VERTEX_A,
        DONT_CALL_GET_SUPPORTING_VERTEX_B = -1,
    };
    enum ReduceDimensionResult {
        REDUCE_DIMENSION_OK,
        REDUCE_DIMENSION_PENETRATION,
    };
    struct GetClosesetPointInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosesetPointInput);
        hkPadSpu<const hkTransformf *> m_aTb;
        hkPadSpu<const hkTransformf *> m_transformA;
        hkPadSpu<const hkpConvexShape *> m_shapeA;
        hkPadSpu<const hkpConvexShape *> m_shapeB;
        hkPadSpu<float> m_collisionTolerance;
    };
    enum SupportTypes {
        BUILD_NEG_SUPPORT = -1,
        BUILD_NO_SUPPORT,
        BUILD_POS_SUPPORT,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGsk);
    hkpGsk();
    void init(const hkpConvexShape *, const hkpConvexShape *, const hkpGskCache &);
    hkpGskStatus getClosestFeature(const hkpConvexShape *, const hkpConvexShape *, const hkTransformf &, hkVector4f &);
    void convertFeatureToClosestDistance(const hkVector4f &, hkpGskOut &);
    static hkResult getClosestPoint(const GetClosesetPointInput &, hkpGskCache &, hkVector4f &, hkVector4f &);
    void getClosestPointAinA(const hkVector4f &, hkVector4f &);
    void checkForChangesAndUpdateCache(hkpGskCache &) const;
    static void codeBegin();
    static void codeEnd();
    void print();
protected:
    ReduceDimensionResult reduceDimension();
    void reduceDimensionExtended();
    void handlePenetration(const hkpConvexShape *, const hkpConvexShape *, const hkTransformf &);
    void setFeatureChange(int);
public:
    void exitAndExportCacheImpl(hkpGskCache &) const;
protected:
    int checkTriangleBoundaries(const hkVector4f &, hkVector4f *, SupportTypes);
    NextCase processEdgeTriangle(hkVector4f *, hkVector4f *, hkPadSpu<int> &, hkPadSpu<int> &, hkBool, SupportTypes);
public:
    hkPadSpu<int> m_dimA;
    hkPadSpu<int> m_dimB;
    hkPadSpu<int> m_maxDimA;
    hkPadSpu<int> m_maxDimB;
    hkPadSpu<unsigned int> m_doNotHandlePenetration;
    hkPadSpu<int> m_featureChange;
    hkcdVertex m_verticesA[4];
    hkVector4f m_dummy[4];
    hkVector4f m_verticesBinA[4];
    hkcdVertex m_verticesBinB[4];
    hkVector4f m_support;
    hkLineSegmentUtil::ClosestLineSegLineSegResult m_closestLineLineResult;
protected:
    hkVector4f m_checkTriangleDots;
    hkPadSpu<int> m_lastDimB;
    SupportState m_supportState;
};
