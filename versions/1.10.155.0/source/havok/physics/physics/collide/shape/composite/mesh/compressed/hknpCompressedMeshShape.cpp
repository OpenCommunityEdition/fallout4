#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"

namespace hkAabbUtil { void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &); }

int hknpCompressedMeshShape::calcSize() const {
    return 160;
}

void hknpCompressedMeshShape::calcAabb(const hkTransformf &arTransformf, hkAabb &arAabb) const {
    hkAabbUtil::calcAabb(arTransformf, getAabb(), arAabb);
}
