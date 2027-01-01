#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkIntVector;
struct hkContainerHeapAllocator;
struct hkKeyPair;
template <class T, class U> class hkArray;
namespace hkcdPlanarGeometryPrimitives { struct Plane; }

class hkcdPlanarGeometryWeldUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdPlanarGeometryWeldUtil);
    static void weldPlanes(const hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    static void computeMappingBetweenPlaneSets(const hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, const hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, int);
    static void getPotentiallyCollidingPoints(hkArray<hkIntVector, hkContainerHeapAllocator> &, unsigned int, hkArray<hkKeyPair, hkContainerHeapAllocator> &);
};
