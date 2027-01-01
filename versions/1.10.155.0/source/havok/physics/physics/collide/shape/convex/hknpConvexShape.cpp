#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/physics/physics/collide/shape/hknpshapeutil.h"
#include "havok/source/physics/physics/hknptypes.h"

hkResult hknpConvexShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &arBuildSurfaceGeometryConfig,
                                               hkGeometry *apGeometry) const {
    return hknpShapeUtil::createConvexHullGeometry(*this, arBuildSurfaceGeometryConfig.m_radiusMode, apGeometry, 0xFFFF);
}

int hknpConvexShape::getShapeKeys(unsigned int *apValue, int aiValue, unsigned int auiValue,
                                  const hknpShape::GetShapeKeysConfig &arGetShapeKeysConfig) const {
    if (auiValue == 0xFFFFFFFF) {
        *apValue = arGetShapeKeysConfig.m_parentShapeKeyPath.getKey();
        return 1;
    }
    return 0;
}

int hknpConvexShape::getLeafShapes(const unsigned int *apValue, int aiValue, hknpShapeCollector *apHknpShapeCollector) const {
    apHknpShapeCollector->m_flags &= ~hknpShapeCollector::COLLECTOR_HAS_BEEN_RESET;
    apHknpShapeCollector->m_shapeOut = this;
    return 1;
}

int hknpConvexShape::getNumberOfSupportVertices() const {
    return m_vertices.getSize();
}
