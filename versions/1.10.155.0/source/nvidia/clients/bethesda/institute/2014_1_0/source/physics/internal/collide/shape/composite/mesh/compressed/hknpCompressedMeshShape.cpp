#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.local.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

void hknpCompressedMeshShape::optimizeForSpeed(bool enable) {
    m_data->m_simdTree.clear();
    if (enable)
        m_data->m_meshTree.buildSimdTree(m_data->m_simdTree);
}

const hkAabb &hknpCompressedMeshShape::getAabb() const {
    return m_data->m_meshTree.m_domain;
}

namespace {

CustomGeometryConverter::CustomGeometryConverter(hknpShape::ConvexRadiusDisplayMode radiusMode, float defaultConvexRadius) :
                                                 m_radiusMode(radiusMode), m_defaultConvexRadius(defaultConvexRadius) {}

}  // namespace

int hknpCompressedMeshShape::getNumPrimitiveKeys() const {
    return m_data->m_meshTree.m_numPrimitiveKeys;
}
