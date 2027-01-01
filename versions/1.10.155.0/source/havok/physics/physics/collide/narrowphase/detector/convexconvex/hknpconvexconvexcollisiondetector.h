#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/physics/physics/hknptypes.h"

class hkMonitorStream;
class hknpCollideTimers;
class hknpCollisionCacheStream;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
struct hknpCsContactJacInjector;
struct hknpGskCollisionCache;
struct hknpJacobianConsumer;

class hknpConvexConvexCollisionDetector : public hknpCollisionDetector {
public:
    static void collideConvexConvex(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hkMonitorStream *, const hknpCdBody &, hknpCdBody &, hknpGskCollisionCache *, hknpGskCollisionCache *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConvexConvexCollisionDetector);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
};
