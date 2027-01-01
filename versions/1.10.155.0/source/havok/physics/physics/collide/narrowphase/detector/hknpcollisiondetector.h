#pragma once
#include "havok/physics/physics/hknptypes.h"

class hknpCollideTimers;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
class hknpInternalCollideSharedData;
class hknpModifierSharedData;
class hknpShape;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
struct hknpCompositeCollisionCache;
struct hknpCsContactJacInjector;
struct hknpJacobianConsumer;

class hknpCollisionDetector {
public:
    virtual ~hknpCollisionDetector() {}
    virtual void collide(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCollisionCache *, hknpCsContactJacInjector *);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum) = 0;
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum) = 0;
    hknpCollisionDetector() : m_useChildCaches(0) {}
    unsigned int m_useChildCaches;
};

class hknpCompositeCollisionDetector : public hknpCollisionDetector {
public:
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *) = 0;
    virtual void moveAndConsumeChildCachesZeroJacobianPointers(const hknpSimulationThreadContext &, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *);
    virtual void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext &, hknpCompositeCollisionCache *, hknpCollisionCacheWriter *);
    hknpCompositeCollisionDetector() { m_useChildCaches = 1; }
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
};

class hknpSetShapeKeyACdDetector : public hknpCollisionDetector {
public:
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
};

class hknpShapeKeyArrayCacheCdDetector : public hknpCollisionDetector {
public:
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, hknpCollisionCacheDestructReason::Enum);
};
