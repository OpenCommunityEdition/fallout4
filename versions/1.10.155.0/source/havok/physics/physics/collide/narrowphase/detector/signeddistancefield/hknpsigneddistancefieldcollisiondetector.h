#pragma once
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"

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

class hknpSignedDistanceFieldCollisionDetector : public hknpCompositeCollisionDetector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
};
