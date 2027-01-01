#pragma once
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"

class hkAabb;
class hknpCollideTimers;
class hknpCollisionCacheConsumer;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
class hknpInternalCollideSharedData;
class hknpShape;
class hknpSimulationThreadContext;
struct hkContainerHeapAllocator;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCollisionQueryContext;
struct hknpCollisionShapeKeyArrayCache;
struct hknpCompositeCollisionCache;
struct hknpCsContactJacInjector;
struct hknpCvxCompositeKeysTimers;
struct hknpJacobianConsumer;
struct hknpManifold;
struct hknpQueryAabbTimers;
struct hknpQueryFilterData;
struct hknpReuseContactCacheTimers;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T, class U> class hkArray;

class hknpConvexCompositeCollisionDetector : public hknpCompositeCollisionDetector {
public:
    static unsigned short getMaximumLinearTim(const hknpSolverInfo *, const hknpCdBody *, const hknpCdBody *);
    static int queryAabbWithNmp(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpShape &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *, hknpQueryAabbTimers *);
    static void collideConvexWithCompositeKeys(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, const hknpCdBody &, hknpCdBody *, const unsigned int *, int, int, hknpCollisionShapeKeyArrayCache *, hknpCollisionCacheConsumer *, hknpCollisionCacheWriter *, hknpManifold *, hknpJacobianConsumer *, hknpCsContactJacInjector *, unsigned short *, unsigned int *, hknpCvxCompositeKeysTimers *);
    static void reuseConvexWithComposite(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, const hknpCdBody &, hknpCdBody *, int, hknpCollisionCacheConsumer *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpReuseContactCacheTimers *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
};
