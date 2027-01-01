#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasecastcollector.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastinput.h"

class hkpBroadPhase;
class hkpBroadPhaseHandle;
class hkpCollisionFilter;
class hkpRayCollidableFilter;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;

class hkpSimpleWorldRayCaster : public hkpBroadPhaseCastCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleWorldRayCaster);
    hkpSimpleWorldRayCaster() {}
    virtual ~hkpSimpleWorldRayCaster() {}
    void castRay(const hkpBroadPhase &, const hkpWorldRayCastInput &, const hkpCollisionFilter *, const char *, hkpWorldRayCastOutput &);
    void castRay(const hkpBroadPhase &, const hkpWorldRayCastInput &, const hkpCollisionFilter *, hkpWorldRayCastOutput &);
    void castRayGroup(const hkpBroadPhase &, const hkpWorldRayCastInput *, int, const hkpCollisionFilter *, hkpWorldRayCastOutput *);
    void castRaysFromSinglePoint(const hkpBroadPhase &, const hkpWorldRayCastInput *, int, const hkpCollisionFilter *, const char *, hkpWorldRayCastOutput *);
protected:
    virtual float addBroadPhaseHandle(const hkpBroadPhaseHandle *, int);
    const hkpWorldRayCastInput *m_input;
    const hkpRayCollidableFilter *m_filter;
    hkpWorldRayCastOutput *m_result;
    hkpShapeRayCastInput m_shapeInput;
};
