#pragma once
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"

class hkcdPlanarGeometry;
class hkcdPlanarSolid;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;

class hkcdPlanarGeometrySimplifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void execute(hkcdPlanarGeometry *, const hkcdVertexGeometry *);
    static void buildSimplifyingSolidForPolygonGroup(hkcdPlanarGeometry *, const hkcdVertexGeometry *, const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarSolid *);
};
