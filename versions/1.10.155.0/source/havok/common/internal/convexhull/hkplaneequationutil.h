#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkBool;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hkPlaneEquationUtil {
public:
    struct IntersectionPoint {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void sort();
        hkVector4f m_location;  // 0x0
        int m_planeA;  // 0x10
        int m_planeB;  // 0x14
        int m_planeC;  // 0x18
    };
    struct VisitedEdge {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool operator==(const hkPlaneEquationUtil::VisitedEdge &);
        int m_planeA;  // 0x0
        int m_planeB;  // 0x4
        hkPlaneEquationUtil::IntersectionPoint * m_fromPoint;  // 0x8
        hkVector4f m_intersectionLineDir;  // 0x10
    };
    struct hkpPlaneEqnIndexPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool operator==(const hkPlaneEquationUtil::hkpPlaneEqnIndexPair &);
        int m_first;  // 0x0
        int m_second;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkResult getConvexVerticesFromPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkResult getStartingPoint(const hkArray<hkVector4f, hkContainerHeapAllocator> &, int &, int &, hkPlaneEquationUtil::IntersectionPoint &, hkPlaneEquationUtil::IntersectionPoint &);
    static hkResult findTriPlaneIntersectionPoint(const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, int, hkPlaneEquationUtil::IntersectionPoint &);
    static hkResult findPlanarIntersections(const hkVector4f &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, hkPlaneEquationUtil::IntersectionPoint &, hkPlaneEquationUtil::IntersectionPoint &);
    static hkBool isNextIntersectionPoint(const hkVector4f &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, hkVector4f &, hkArray<hkPlaneEquationUtil::IntersectionPoint, hkContainerHeapAllocator> &);
    static void calculateIntersectionLine(const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, int, hkVector4f &);
    static void walkAlongEdge(hkPlaneEquationUtil::VisitedEdge &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkPlaneEquationUtil::VisitedEdge, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
private:
    static hkBool vectorLessAndMergeCoordinates(hkVector4f &, hkVector4f &);
    static void weldXsortedVertices(float, hkArray<hkVector4f, hkContainerHeapAllocator> &, int &);
};
