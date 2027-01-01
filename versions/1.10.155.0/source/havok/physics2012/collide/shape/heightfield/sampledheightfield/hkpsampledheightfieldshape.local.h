#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/query/hkprayhitcollector.h"

class hkpCdBody;
struct hkpShapeRayCastCollectorOutput;
struct hkpShapeRayCastOutput;

namespace {

struct NearestHitCollector : public hkpRayHitCollector {
    NearestHitCollector(hkpShapeRayCastOutput &);
    virtual void addRayHit(const hkpCdBody &, const hkpShapeRayCastCollectorOutput &);
    hkBool m_hasHit;
    hkpShapeRayCastOutput &m_output;
};

struct RotateNormalHitCollector : public hkpRayHitCollector {
    RotateNormalHitCollector(hkpRayHitCollector &);
    virtual void addRayHit(const hkpCdBody &, const hkpShapeRayCastCollectorOutput &);
    hkpRayHitCollector &m_collector;
};

}  // namespace `anonymous-namespace'
