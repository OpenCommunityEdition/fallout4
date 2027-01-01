#pragma once
#include "havok/common/internal/convexhull/deprecated/hkgeomconvexhullbuilder.h"

class hkBool;
class hkGeomHull;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeomConvexHullTolerances;
template <class T, class U> class hkArray;

class hkGeomConvexHullTester {
public:
    static hkBool isValidHull(const hkGeomConvexHullTolerances &, const hkVector4f *, int, hkGeomHull &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkBool checkPlaneEquations(hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, float);
    static hkBool isValidPlanarHull(hkArray<hkVector4f, hkContainerHeapAllocator> &, hkGeomHull &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkGeomConvexHullBuilder::PlaneAndPoints, hkContainerHeapAllocator> &, float);
    static hkBool isValidNonPlanarHull(hkArray<hkVector4f, hkContainerHeapAllocator> &, hkGeomHull &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkGeomConvexHullBuilder::PlaneAndPoints, hkContainerHeapAllocator> &, float);
    static hkBool findSameEdges(const hkGeomConvexHullBuilder::PlaneAndPoints &, const hkGeomConvexHullBuilder::PlaneAndPoints &, hkBool &, hkBool &, hkBool &);
};
