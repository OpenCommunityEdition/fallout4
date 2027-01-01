#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkAabb;
class hkIntSpaceUtil;
class hkRotationf;
class hkTransformf;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpAabbQuery;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpClosestPointsQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;

class hknpBroadPhase {
public:
    enum UpdateMode {
        UPDATE_DYNAMIC,
        UPDATE_ALL,
    };
    struct AabbQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        AabbQuery(const hknpAabbQuery &, const hkIntSpaceUtil &);
        AabbQuery();
        hkAabb16 m_aabb16;  // 0x0
        const hknpCollisionFilter * m_collisionFilter;  // 0x10
        hknpQueryFilterData m_filterData;  // 0x18
        const hknpBody * m_bodies;  // 0x28
    };
    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId *, int, hknpBody *) = 0;
    virtual void removeBodies(const hknpBodyId *, int, hknpBody *) = 0;
    virtual void markBodiesDirty(hknpBodyId *, int) = 0;
    virtual void update(hknpBody *, hknpBroadPhase::UpdateMode) = 0;
    virtual void optimize(hknpBody * bodyBuffer);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld *, hknpSimulationContext *, hkBlockStream<hknpBodyIdPair> *, hkTaskGraph *) = 0;
    virtual void getExtents(hkAabb16 &) const = 0;
    virtual void findAllPairs(const hknpSimulationThreadContext &, hkBlockStream<hknpBodyIdPair>::Writer *) = 0;
    virtual void findNewPairs(const hknpSimulationThreadContext &, hknpBody *, const hkAabb16 *, hkBlockStream<hknpBodyIdPair>::Writer *) = 0;
    virtual void queryAabb(const hknpBroadPhase::AabbQuery &, hkArray<hknpBodyId, hkContainerHeapAllocator> &) const = 0;
    virtual void queryAabbNmp(const hknpBroadPhase::AabbQuery &, const hkAabb16 &, hkAabb *, hkArray<hknpBodyId, hkContainerHeapAllocator> &) const = 0;
    virtual void castRay(const hknpRayCastQuery &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *) const = 0;
    virtual void castShape(const hknpShapeCastQuery &, const hkRotationf &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) const = 0;
    virtual void queryPoint(const hknpPointQuery &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *) const = 0;
    virtual void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
