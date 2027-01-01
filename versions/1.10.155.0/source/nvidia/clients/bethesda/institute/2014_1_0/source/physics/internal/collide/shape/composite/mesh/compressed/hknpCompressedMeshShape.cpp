#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.local.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

void hknpCompressedMeshShape::optimizeForSpeed(bool enable) {
    m_data->m_simdTree.clear();
    if (enable)
        m_data->m_meshTree.buildSimdTree(m_data->m_simdTree);
}

void hknpCompressedMeshShape::computeRuntimeInfo() {
    m_numTriangles = 0;
    m_numConvexShapes = 0;
    hknpCompressedMeshShapeTree *mesh = &m_data->m_meshTree;
    for (int primitiveIndex = 0; primitiveIndex < mesh->m_primitives.getSize(); ++primitiveIndex) {
        switch (mesh->m_primitives[primitiveIndex].getType()) {
        case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
            ++m_numTriangles;
            break;
        case hkcdStaticMeshTreeBase::Primitive::QUAD:
            m_numTriangles += 2;
            break;
        case hkcdStaticMeshTreeBase::Primitive::CUSTOM:
            ++m_numConvexShapes;
            break;
        }
    }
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
