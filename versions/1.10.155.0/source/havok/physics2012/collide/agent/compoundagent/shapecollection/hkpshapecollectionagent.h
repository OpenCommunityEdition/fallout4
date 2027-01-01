#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"

class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollisionDispatcher;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpShapeCollectionAgent : public hkpCollisionAgent {
public:
    struct KeyAgentPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(KeyAgentPair);
        unsigned int m_key;
        hkpCollisionAgent *m_agent;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpShapeCollectionAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void linearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    virtual void cleanup(hkpConstraintOwner &);
    virtual void updateShapeCollectionFilter(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpConstraintOwner &);
    virtual void invalidateTim(const hkpCollisionInput &);
    virtual void warpTime(float, float, const hkpCollisionInput &);
    hkpShapeCollectionAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createListAAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createListBAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
protected:
    int getAgentIndex(unsigned int);
    hkInplaceArray<KeyAgentPair, 4, hkContainerHeapAllocator> m_agents;
};
