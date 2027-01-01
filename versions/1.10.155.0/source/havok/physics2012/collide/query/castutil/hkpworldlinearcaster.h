#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasecastcollector.h"

class hkpBroadPhase;
class hkpBroadPhaseHandle;
class hkpCdPointCollector;
class hkpCollidable;
class hkpCollidableCollidableFilter;
struct hkpCollisionAgentConfig;
struct hkpCollisionInput;
struct hkpLinearCastInput;

class hkpWorldLinearCaster : public hkpBroadPhaseCastCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldLinearCaster);
    hkpWorldLinearCaster();
    virtual ~hkpWorldLinearCaster() {}
    void linearCast(const hkpBroadPhase &, const hkpCollidable *, const hkpLinearCastInput &, const hkpCollidableCollidableFilter *, const hkpCollisionInput &, hkpCollisionAgentConfig *, char *, hkpCdPointCollector &, hkpCdPointCollector *);
protected:
    virtual float addBroadPhaseHandle(const hkpBroadPhaseHandle *, int);
    const hkpLinearCastInput *m_input;
    const hkpCollidableCollidableFilter *m_filter;
    hkpCdPointCollector *m_castCollector;
    hkpCdPointCollector *m_startPointCollector;
    const hkpCollidable *m_collidableA;
    hkcdShapeType::ShapeTypeEnum m_typeA;
    hkpLinearCastCollisionInput m_shapeInput;
};
