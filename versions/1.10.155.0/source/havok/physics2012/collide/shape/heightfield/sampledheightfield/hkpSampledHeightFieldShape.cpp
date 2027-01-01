#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldbasecinfo.h"
#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldshape.h"
#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldshape.local.h"
#include "havok/physics2012/collide/shape/query/hkprayhitcollector.h"

hkpSampledHeightFieldShape::~hkpSampledHeightFieldShape() {
}

void hkpSampledHeightFieldShape::getCinfo(hkpSampledHeightFieldBaseCinfo &arSampledHeightFieldBaseCinfo) const {}

namespace {

RotateNormalHitCollector::RotateNormalHitCollector(hkpRayHitCollector &arRayHitCollector) : m_collector(arRayHitCollector) {
    m_earlyOutHitFraction = arRayHitCollector.m_earlyOutHitFraction;
}

}  // namespace
