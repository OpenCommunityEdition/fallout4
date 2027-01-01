#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/hknpcdbody.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/collide/shape/hknpshapeutil.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/hknptypes.h"

int hknpShape::selectLevelOfDetail(const hknpSolverInfo &arHknpSolverInfo, const hknpCdBody &arHknpCdBody, int aiValue) const {
    return 0;
}

void hknpShape::queryPointImpl(hknpCollisionQueryContext *apHknpCollisionQueryContext, const hknpPointQuery &arHknpPointQuery,
                               const hknpQueryFilterData &arHknpQueryFilterData, const hknpShapeQueryInfo &arHknpShapeQueryInfo,
                               hknpCollisionQueryCollector *apHknpCollisionQueryCollector) const {
    hknpShapeUtil::queryPointUsingSphereShape(apHknpCollisionQueryContext, arHknpPointQuery, this, arHknpQueryFilterData,
        arHknpShapeQueryInfo, apHknpCollisionQueryCollector);
}

hknpShapeMassProperties::hknpShapeMassProperties(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hkReferencedObject(aFinishLoadedObjectFlag) {}

hknpShape::hknpShape(hkFinishLoadedObjectFlag dispatchType) : hkReferencedObject(dispatchType) {}

hknpShapeSignals *hknpShape::getMutationSignals() {
    return 0;
}

hkResult hknpShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &arBuildSurfaceGeometryConfig,
                                         hkGeometry *apGeometry) const {
    return hkResult(HK_FAILURE);
}

void hknpShape::checkConsistency() const {}
