#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapecinfo.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

namespace hkAabbUtil { void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &); }

hknpCompressedMeshShape::hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo &arHknpCompressedMeshShapeCinfo) : m_data(0) {
    m_flags.orWith(hknpShape::NO_GET_SHAPE_KEYS_ON_SPU);
    m_convexRadius = arHknpCompressedMeshShapeCinfo.m_convexRadius;
    buildInternalData(arHknpCompressedMeshShapeCinfo);
    if (arHknpCompressedMeshShapeCinfo.m_mergeCoplanarTriangles)
        mergeCoplanarTriangles(arHknpCompressedMeshShapeCinfo.m_mergeCoplanarTrianglesTolerance);
    if (arHknpCompressedMeshShapeCinfo.m_flagInteriorTriangles)
        flagInteriorTriangles(1.2217305f);
    if (arHknpCompressedMeshShapeCinfo.m_optimizeForSpeed)
        optimizeForSpeed(true);
    computeRuntimeInfo();
}

int hknpCompressedMeshShape::calcSize() const {
    return 160;
}

void hknpCompressedMeshShape::calcAabb(const hkTransformf &arTransformf, hkAabb &arAabb) const {
    hkAabbUtil::calcAabb(arTransformf, getAabb(), arAabb);
}
