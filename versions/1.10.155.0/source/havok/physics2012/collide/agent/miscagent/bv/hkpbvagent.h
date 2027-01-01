#pragma once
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

class hkpBvAgent : public hkpCollisionAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBvAgent);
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
    virtual void removePoint(unsigned short);
    virtual void commitPotential(unsigned short);
    virtual void createZombie(unsigned short);
    static void registerAgainstListAgent(hkpCollisionDispatcher *);
protected:
    hkpBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    virtual ~hkpBvAgent() {}
    static hkpCollisionAgent *createBvShapeAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createShapeBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    hkpCollisionAgent *m_boundingVolumeAgent;
    hkpCollisionAgent *m_childAgent;
};
