#include "havok/cloth/cloth/collide/shape/convexgeometry/hclconvexgeometryshape.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/hkstridedvertices.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

void _createConvexGeometry(hkgpConvexHull &, const hkStridedVertices &, hkGeometry &, bool);

void hclConvexGeometryShape::createConvexGeometry(const hkStridedVertices &a, hkGeometry &b, bool c) {
    hkgpConvexHull buf;
    _createConvexGeometry(buf, a, b, c);
}

void hclConvexGeometryShape::createConvexGeometry(const hkStridedVertices &arStridedVertices, hkGeometry &arGeometry,
                                                  hkArray<hkVector4f, hkContainerHeapAllocator> &arArray, bool abValue) {
    hkgpConvexHull kHkgpConvexHull;
    _createConvexGeometry(kHkgpConvexHull, arStridedVertices, arGeometry, abValue);
    kHkgpConvexHull.fetchPlanes(arArray);
}

hclConvexGeometryShape::~hclConvexGeometryShape() {
}
