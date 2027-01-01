#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/internal/collide/bvcompressedmesh/hkpbvcompressedmeshshape.h"
#include "havok/physics2012/internal/collide/bvcompressedmesh/hkpbvcompressedmeshshape.local.h"

hkpBvCompressedMeshShapeGc::hkpBvCompressedMeshShapeGc() : m_includeKeys(0), m_excludeKeys(0) {}

int hkpBvCompressedMeshShape::calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &arCalcSizeForSpuInput, int aiValue) const {
    return 272;
}
