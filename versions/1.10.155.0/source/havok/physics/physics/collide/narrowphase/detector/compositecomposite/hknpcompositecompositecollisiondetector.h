#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"

class hknpCollideTimers;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
class hknpInternalCollideSharedData;
class hknpShape;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCompositeCollisionCache;
struct hknpCsContactJacInjector;
struct hknpJacobianConsumer;

class hknpCompositeCompositeCollisionDetector : public hknpCompositeCollisionDetector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompositeCompositeCollisionDetector);
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
};
