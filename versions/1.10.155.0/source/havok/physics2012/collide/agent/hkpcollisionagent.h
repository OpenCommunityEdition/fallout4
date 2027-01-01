#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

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

class hkpCollisionAgent : public hkReferencedObject {
public:
    typedef void (*RegisterAgentFunction)(hkpCollisionDispatcher *);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &) = 0;
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &) = 0;
    virtual void linearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *) = 0;
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &) = 0;
    virtual void cleanup(hkpConstraintOwner &) = 0;
    virtual void updateShapeCollectionFilter(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpConstraintOwner &) {}
    virtual void invalidateTim(const hkpCollisionInput &);
    virtual void warpTime(float, float, const hkpCollisionInput &);
    virtual void removePoint(unsigned short);
    virtual void commitPotential(unsigned short);
    virtual void createZombie(unsigned short);
    HK_DECLARE_CLASS_ALLOCATOR(hkpCollisionAgent);
protected:
    virtual ~hkpCollisionAgent() {}
    hkpCollisionAgent(hkpContactMgr *);
public:
    hkpContactMgr *getContactMgr();
    static void (*registerHeightFieldAgent)(hkpCollisionDispatcher *);
protected:
    hkpContactMgr *m_contactMgr;
};
