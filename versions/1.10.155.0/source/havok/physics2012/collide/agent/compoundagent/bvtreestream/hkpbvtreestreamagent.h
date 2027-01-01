#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent3/machine/1n/hkpagent1ntrack.h"

class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollisionDispatcher;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkpAgent3ProcessInput;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
template <class T, class U> class hkArray;

class hkpBvTreeStreamAgent : public hkpCollisionAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBvTreeStreamAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    static void registerConvexListAgent(hkpCollisionDispatcher *);
    static void registerMultiRayAgent(hkpCollisionDispatcher *);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void cleanup(hkpConstraintOwner &);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    virtual void linearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void updateShapeCollectionFilter(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpConstraintOwner &);
    virtual void invalidateTim(const hkpCollisionInput &);
    virtual void warpTime(float, float, const hkpCollisionInput &);
protected:
    hkResult prepareCollisionPartnersProcess(hkpAgent3ProcessInput &, hkArray<unsigned int, hkContainerHeapAllocator> &);
    hkpBvTreeStreamAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    virtual ~hkpBvTreeStreamAgent() {}
public:
    static hkpCollisionAgent *createShapeBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createBvTreeShapeAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *dispatchBvTreeConvexList(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *dispatchConvexListBvTree(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
protected:
    hkpCollisionDispatcher *m_dispatcher;
    hkAabb m_cachedAabb;
    hkpAgent1nTrack m_agentTrack;
};
