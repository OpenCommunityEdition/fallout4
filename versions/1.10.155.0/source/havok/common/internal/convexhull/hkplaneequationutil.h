#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class Allocator> class hkArray;

class hkPlaneEquationUtil {
public:
    struct IntersectionPoint {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IntersectionPoint);
        void sort();
        hkVector4f m_location;
        int m_planeA;
        int m_planeB;
        int m_planeC;
    };
    struct VisitedEdge {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VisitedEdge);
        hkBool operator==(const VisitedEdge &);
        int m_planeA;
        int m_planeB;
        IntersectionPoint *m_fromPoint;
        hkVector4f m_intersectionLineDir;
    };
    struct hkpPlaneEqnIndexPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPlaneEqnIndexPair);
        hkBool operator==(const hkpPlaneEqnIndexPair &);
        int m_first;
        int m_second;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPlaneEquationUtil);
    static hkResult getConvexVerticesFromPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkResult getStartingPoint(const hkArray<hkVector4f, hkContainerHeapAllocator> &, int &, int &, IntersectionPoint &, IntersectionPoint &);
    static hkResult findTriPlaneIntersectionPoint(const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, int, IntersectionPoint &);
    static hkResult findPlanarIntersections(const hkVector4f &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, IntersectionPoint &, IntersectionPoint &);
    static hkBool isNextIntersectionPoint(const hkVector4f &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, hkVector4f &, hkArray<IntersectionPoint, hkContainerHeapAllocator> &);
    static void calculateIntersectionLine(const hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, int, hkVector4f &);
    static void walkAlongEdge(VisitedEdge &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<VisitedEdge, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
private:
    static hkBool vectorLessAndMergeCoordinates(hkVector4f &, hkVector4f &);
    static void weldXsortedVertices(float, hkArray<hkVector4f, hkContainerHeapAllocator> &, int &);
};
