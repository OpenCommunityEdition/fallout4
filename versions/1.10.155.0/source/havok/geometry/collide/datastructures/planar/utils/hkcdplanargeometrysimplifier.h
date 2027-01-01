#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"

class hkcdPlanarGeometry;
class hkcdPlanarSolid;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;

class hkcdPlanarGeometrySimplifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdPlanarGeometrySimplifier);
    static void execute(hkcdPlanarGeometry *, const hkcdVertexGeometry *);
    static void buildSimplifyingSolidForPolygonGroup(hkcdPlanarGeometry *, const hkcdVertexGeometry *, const hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarSolid *);
};
