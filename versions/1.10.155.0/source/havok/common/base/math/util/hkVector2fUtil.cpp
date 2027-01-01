#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/util/hkvector2futil.local.h"
#include "havok/common/base/math/vector/hkvector2f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkVector2Util { hkResult convexHullIndices(const hkArrayBase<hkVector2f> &, hkArrayBase<int> &); }

namespace hkVector2Util { namespace {

IndexedLess::IndexedLess(const hkArrayBase<hkVector2f> &arArrayBase) : m_a(arArrayBase) {}

}}  // namespace hkVector2Util

namespace hkVector2Util {

void convexHullVertices(const hkArrayBase<hkVector2f> &points, hkArray<hkVector2f, hkContainerHeapAllocator> &hullOut) {
    hkArray<int, hkContainerTempAllocator> indices;
    indices.setSize(points.getSize());
    convexHullIndices(points, indices);
    hullOut.reserveExactly(indices.getSize());
    for (int i = 0; i < indices.getSize(); ++i)
        hullOut.pushBackUnchecked(points[indices[i]]);
}

int getStackSizeInBytesRequiredForConvexHullIndices(int aiValue) {
    return static_cast<__int64>(aiValue) * 5 << 2;
}

}  // namespace hkVector2Util
