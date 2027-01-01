#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/util/linearcast/hkpiterativelinearcastagent.h"

class hkContactPoint;
class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollisionAgent;
class hkpCollisionDispatcher;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpSphereCapsuleAgent : public hkpIterativeLinearCastAgent {
public:
    enum ClosestPointResult {
        ST_CP_MISS,
        ST_CP_HIT,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpSphereCapsuleAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    virtual void cleanup(hkpConstraintOwner &);
protected:
    hkpSphereCapsuleAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createSphereCapsuleAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createCapsuleSphereAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
private:
    static ClosestPointResult getClosestPointInl(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkContactPoint &);
protected:
    static ClosestPointResult getClosestPoint(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkContactPoint &);
    unsigned short m_contactPointId;
};
