#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.local.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"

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
