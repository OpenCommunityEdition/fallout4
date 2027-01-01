#pragma once

class hkIntVector;
struct hkContainerHeapAllocator;
struct hkKeyPair;
template <class T, class U> class hkArray;
namespace hkcdPlanarGeometryPrimitives { struct Plane; }

class hkcdPlanarGeometryWeldUtil {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void weldPlanes(const hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    static void computeMappingBetweenPlaneSets(const hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, const hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, int);
    static void getPotentiallyCollidingPoints(hkArray<hkIntVector, hkContainerHeapAllocator> &, unsigned int, hkArray<hkKeyPair, hkContainerHeapAllocator> &);
};
