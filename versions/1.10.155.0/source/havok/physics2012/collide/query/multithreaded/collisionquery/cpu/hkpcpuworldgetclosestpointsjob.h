#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasecastcollector.h"

class hkpBroadPhaseHandle;
class hkpCollidable;
class hkpFixedBufferCdPointCollector;
class hkpGroupFilter;

class hkCpuWorldGetClosestPointsCollector : public hkpBroadPhaseCastCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCpuWorldGetClosestPointsCollector);
protected:
    virtual float addBroadPhaseHandle(const hkpBroadPhaseHandle *, int);
public:
    const hkpGroupFilter *m_filter;
    hkpFixedBufferCdPointCollector *m_castCollector;
    const hkpCollidable *m_collidable;
    hkcdShapeType::ShapeTypeEnum m_shapeType;
    hkpLinearCastCollisionInput m_input;
};
