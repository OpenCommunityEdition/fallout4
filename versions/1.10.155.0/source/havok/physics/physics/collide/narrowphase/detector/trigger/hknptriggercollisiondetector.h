#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/physics/physics/hknptypes.h"

class hknpCollisionCacheStream;
class hknpModifierSharedData;
class hknpShape;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
struct hknpCsContactJacInjector;

class hknpTriggerCollisionDetector : public hknpCollisionDetector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpTriggerCollisionDetector);
    hknpTriggerCollisionDetector() {}
    virtual ~hknpTriggerCollisionDetector() {}
    virtual void collide(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCollisionCache *, hknpCsContactJacInjector *);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
};
