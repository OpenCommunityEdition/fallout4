#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConvexCompositeCollisionDetector);
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
};
