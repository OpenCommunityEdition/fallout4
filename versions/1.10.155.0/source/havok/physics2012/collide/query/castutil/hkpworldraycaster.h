#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasecastcollector.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastinput.h"

class hkpBroadPhase;
class hkpBroadPhaseHandle;
class hkpCollisionFilter;
class hkpRayCollidableFilter;
class hkpRayHitCollector;
struct hkpWorldRayCastInput;

class hkpWorldRayCaster : public hkpBroadPhaseCastCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldRayCaster);
    hkpWorldRayCaster() {}
    virtual ~hkpWorldRayCaster() {}
    void castRay(const hkpBroadPhase &, const hkpWorldRayCastInput &, const hkpCollisionFilter *, const char *, hkpRayHitCollector &);
    void castRayGroup(const hkpBroadPhase &, const hkpWorldRayCastInput *, int, const hkpCollisionFilter *, hkpRayHitCollector *, int);
    void castRaysFromSinglePoint(const hkpBroadPhase &, const hkpWorldRayCastInput *, int, const hkpCollisionFilter *, const char *, hkpRayHitCollector *, int);
protected:
    virtual float addBroadPhaseHandle(const hkpBroadPhaseHandle *, int);
    const hkpWorldRayCastInput *m_input;
    const hkpRayCollidableFilter *m_filter;
    hkpRayHitCollector *m_collectorBase;
    int m_collectorStriding;
    hkpShapeRayCastInput m_shapeInput;
};
