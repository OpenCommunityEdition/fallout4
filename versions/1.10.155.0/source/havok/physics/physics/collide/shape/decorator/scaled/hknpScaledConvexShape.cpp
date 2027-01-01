#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.local.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/collide/shape/hknpshapeutil.h"
#include "havok/source/physics/physics/hknptypes.h"

namespace {

void hknpScaledConvexShapeScaleAndTransformCollector::reset() {
    m_childCollector->reset();
}

bool hknpScaledConvexShapeScaleAndTransformCollector::hasHit() const {
    return m_childCollector->hasHit();
}

int hknpScaledConvexShapeScaleAndTransformCollector::getNumHits() const {
    return m_childCollector->getNumHits();
}

const hknpCollisionResult *hknpScaledConvexShapeScaleAndTransformCollector::getHits() const {
    return m_childCollector->getHits();
}

}  // namespace

hknpScaledConvexShapeBase::hknpScaledConvexShapeBase(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                     hknpDecoratorShape(aFinishLoadedObjectFlag) {}

int hknpScaledConvexShapeBase::calcSize() const {
    return 96;
}

int hknpScaledConvexShapeBase::getLeafShapes(const unsigned int *apValue, int aiValue, hknpShapeCollector *apHknpShapeCollector) const {
    apHknpShapeCollector->m_flags &= ~hknpShapeCollector::COLLECTOR_HAS_BEEN_RESET;
    apHknpShapeCollector->m_shapeOut = this;
    return 1;
}

int hknpScaledConvexShapeBase::getNumberOfSupportVertices() const {
    return m_coreShape->getNumberOfSupportVertices();
}

void hknpScaledConvexShapeBase::queryPointImpl(hknpCollisionQueryContext *apHknpCollisionQueryContext,
                                               const hknpPointQuery &arHknpPointQuery, const hknpQueryFilterData &arHknpQueryFilterData,
                                               const hknpShapeQueryInfo &arHknpShapeQueryInfo,
                                               hknpCollisionQueryCollector *apHknpCollisionQueryCollector) const {
    hknpShapeUtil::queryPointUsingSphereShape(apHknpCollisionQueryContext, arHknpPointQuery, this, arHknpQueryFilterData,
        arHknpShapeQueryInfo, apHknpCollisionQueryCollector);
}

int hknpScaledConvexShapeBase::getNumberOfFaces() const {
    return m_coreShape->getNumberOfFaces();
}

hkResult hknpScaledConvexShapeBase::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &arBuildSurfaceGeometryConfig,
                                                         hkGeometry *apGeometry) const {
    return hknpShapeUtil::createConvexHullGeometry(*this, arBuildSurfaceGeometryConfig.m_radiusMode, apGeometry, 0xFFFF);
}

hknpScaledConvexShape::hknpScaledConvexShape(const hknpConvexShape *childShape, const hkVector4f &scale,
    hknpShape::ScaleMode mode) : hknpScaledConvexShapeBase(childShape, scale, mode) {
    const_cast<hknpShape *>(m_coreShape)->addReference();
}

hknpScaledConvexShape::hknpScaledConvexShape(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                             hknpScaledConvexShapeBase(aFinishLoadedObjectFlag) {}

hknpShapeSignals *hknpScaledConvexShape::getMutationSignals() {
    return &m_mutationSignals;
}
