#pragma once
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
#include "havok/source/physics/physics/hknptypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpTriggerCollisionDetector();
    virtual ~hknpTriggerCollisionDetector();
    virtual void collide(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCollisionCache *, hknpCsContactJacInjector *);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
};
