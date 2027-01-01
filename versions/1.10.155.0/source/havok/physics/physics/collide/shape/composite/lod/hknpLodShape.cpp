#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/source/physics/physics/collide/shape/composite/lod/hknplodshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

namespace hkAabbUtil { void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &); }

hknpLodShape::~hknpLodShape() {
    removeReferences(reinterpret_cast<hkReferencedObject const *const *>(m_shapes), m_numLevelsOfDetail, 8);
}

void hknpLodShape::calcAabb(const hkTransformf &arTransformf, hkAabb &arAabb) const {
    hkAabbUtil::calcAabb(arTransformf, m_maximumAabb, arAabb);
}

int hknpLodShape::calcSize() const {
    return 320;
}

hknpShapeType::Enum hknpLodShape::getType() const {
    return hknpShapeType::LOD;
}

hkResult hknpLodShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &arBuildSurfaceGeometryConfig,
                                            hkGeometry *apGeometry) const {
    return m_shapes[arBuildSurfaceGeometryConfig.m_levelOfDetail < m_numLevelsOfDetail - 1 ? arBuildSurfaceGeometryConfig.m_levelOfDetail :
        m_numLevelsOfDetail - 1]->buildSurfaceGeometry(arBuildSurfaceGeometryConfig, apGeometry);
}
