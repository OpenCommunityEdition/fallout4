#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkContactPoint;
struct hkResult;

class hkLineSegmentUtil {
public:
    struct ClosestLineSegLineSegResult {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_closestPointA;  // 0x0
        hkVector4f m_closestAminusClosestB;  // 0x10
        hkPadSpu<float> m_distanceSquared;  // 0x20
        hkSimdFloat32 m_t;  // 0x30
        hkSimdFloat32 m_u;  // 0x40
    };
    struct ClosestPointLineSegResult {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_pointOnEdge;  // 0x0
    };
    struct ClosestPointInfLineInfLineResult {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkPadSpu<float> m_distanceSquared;  // 0x0
        hkPadSpu<float> m_fractionA;  // 0x4
        hkPadSpu<float> m_fractionB;  // 0x8
        hkVector4f m_closestPointA;  // 0x10
        hkVector4f m_closestPointB;  // 0x20
    };
    struct IntersectionInfLinePlaneResult {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkPadSpu<float> m_fractionA;  // 0x0
        hkVector4f m_pointOnPlane;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static int closestLineSegLineSeg(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkLineSegmentUtil::ClosestLineSegLineSegResult &);
    static int capsuleCapsuleManifold(const hkVector4f *, float, const hkVector4f *, float, hkContactPoint *);
    static int closestPointLineSeg(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkLineSegmentUtil::ClosestPointLineSegResult &);
    static hkResult closestPointInfLineInfLine(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkLineSegmentUtil::ClosestPointInfLineInfLineResult &);
    static hkResult intersectionInfLinePlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkLineSegmentUtil::IntersectionInfLinePlaneResult &);
};
