#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"
#include "havok/physics2012/collide/shape/compound/tree/hkpbvtreeshape.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

hkpCollisionFilter::hkpCollisionFilter() :
    m_type(HK_FILTER_UNKNOWN) {
}

int hkpCollisionFilter::numShapeKeyHitsLimitBreached(const hkpCollisionInput &arCollisionInput, const hkpCdBody &arCdBody,
                                                     const hkpCdBody &arCdBody2, const hkpBvTreeShape *apBvTreeShape, hkAabb &arAabb,
                                                     unsigned int *apValue, int aiValue) const {
    return aiValue;
}
