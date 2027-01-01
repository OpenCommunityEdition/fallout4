#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/shape/query/hkpaabbcastcollector.h"

class hkBool;
class hkTransformf;
class hkVector4f;
class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollisionDispatcher;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpBvTreeAgent : public hkpCollisionAgent {
public:
    struct hkpBvAgentEntryInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBvAgentEntryInfo);
        unsigned int &getKey() { return m_key; }
        void setKey(unsigned int &);
        unsigned int m_key;
        int m_userInfo;
        hkpCollisionAgent *m_collisionAgent;
    };
    struct LinearCastAabbCastCollector : public hkpAabbCastCollector {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LinearCastAabbCastCollector);
        LinearCastAabbCastCollector(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
        virtual void addHit(unsigned int);
        const hkpCdBody &m_castBody;
        const hkpCdBody &m_bvTreeBody;
        const hkpLinearCastCollisionInput &m_input;
        hkpCdPointCollector &m_castCollector;
        hkpCdPointCollector *m_startCollector;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpBvTreeAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    virtual void linearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void cleanup(hkpConstraintOwner &);
    static void setUseAabbCaching(hkBool);
    static hkBool getUseAabbCaching();
    virtual void updateShapeCollectionFilter(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpConstraintOwner &);
    virtual void invalidateTim(const hkpCollisionInput &);
    virtual void warpTime(float, float, const hkpCollisionInput &);
    static hkResult calcAabbAndQueryTree(const hkpCdBody &, const hkpCdBody &, const hkTransformf &, const hkVector4f &, const hkpProcessCollisionInput &, hkAabb *, hkArray<unsigned int, hkContainerHeapAllocator> &);
    hkpBvTreeAgent(hkpContactMgr *);
protected:
    static hkpCollisionAgent *defaultAgentCreate(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    void prepareCollisionPartnersProcess(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpConstraintOwner &);
    static void calcAabbLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkAabb &);
    static void staticCalcAabb(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkAabb &);
    virtual ~hkpBvTreeAgent() {}
    static hkpCollisionAgent *createShapeBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createBvTreeShapeAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createBvBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
public:
    static hkBool m_useFastUpdate;
protected:
    static hkBool m_useAabbCaching;
    hkArray<hkpBvAgentEntryInfo, hkContainerHeapAllocator> m_collisionPartners;
    hkAabb m_cachedAabb;
};
