#pragma once
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/source/physics/physics/hknptypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
};
