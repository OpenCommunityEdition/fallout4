#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/query/castutil/hkpworldraycastoutput.h"
#include "havok/physics2012/collide/shape/query/hkprayhitcollector.h"

class hkBool;
class hkpCdBody;
struct hkpShapeRayCastCollectorOutput;

class hkpClosestRayHitCollector : public hkpRayHitCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpClosestRayHitCollector);
    hkpClosestRayHitCollector();
    void reset();
    virtual ~hkpClosestRayHitCollector() {}
    hkBool hasHit() const;
    const hkpWorldRayCastOutput &getHit() const;
protected:
    virtual void addRayHit(const hkpCdBody &, const hkpShapeRayCastCollectorOutput &);
    hkpWorldRayCastOutput m_rayHit;
};
