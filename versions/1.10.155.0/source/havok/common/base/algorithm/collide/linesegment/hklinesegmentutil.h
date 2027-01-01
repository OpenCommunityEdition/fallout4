#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkContactPoint;
struct hkResult;

class hkLineSegmentUtil {
public:
    struct ClosestLineSegLineSegResult {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ClosestLineSegLineSegResult);
        hkVector4f m_closestPointA;
        hkVector4f m_closestAminusClosestB;
        hkPadSpu<float> m_distanceSquared;
        hkSimdFloat32 m_t;
        hkSimdFloat32 m_u;
    };
    struct ClosestPointLineSegResult {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ClosestPointLineSegResult);
        hkVector4f m_pointOnEdge;
    };
    struct ClosestPointInfLineInfLineResult {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ClosestPointInfLineInfLineResult);
        hkPadSpu<float> m_distanceSquared;
        hkPadSpu<float> m_fractionA;
        hkPadSpu<float> m_fractionB;
        hkVector4f m_closestPointA;
        hkVector4f m_closestPointB;
    };
    struct IntersectionInfLinePlaneResult {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IntersectionInfLinePlaneResult);
        hkPadSpu<float> m_fractionA;
        hkVector4f m_pointOnPlane;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkLineSegmentUtil);
    static int closestLineSegLineSeg(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, ClosestLineSegLineSegResult &);
    static int capsuleCapsuleManifold(const hkVector4f *, float, const hkVector4f *, float, hkContactPoint *);
    static int closestPointLineSeg(const hkVector4f &, const hkVector4f &, const hkVector4f &, ClosestPointLineSegResult &);
    static hkResult closestPointInfLineInfLine(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, ClosestPointInfLineInfLineResult &);
    static hkResult intersectionInfLinePlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, IntersectionInfLinePlaneResult &);
};
