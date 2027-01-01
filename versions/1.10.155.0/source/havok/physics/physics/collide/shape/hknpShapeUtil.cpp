#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapeutil.h"

namespace { void _buildShapeDisplayGeometriesRecursive(const hknpShape *, const hkTransformf &, const hkVector4f &, hknpShape::ConvexRadiusDisplayMode, bool, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &); }

void hknpShapeUtil::buildShapeDisplayGeometries(const hknpShape *a, const hkTransformf &b, const hkVector4f &c,
    hknpShape::ConvexRadiusDisplayMode d, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &extra) {
    _buildShapeDisplayGeometriesRecursive(a, b, c, d, false, extra);
}
