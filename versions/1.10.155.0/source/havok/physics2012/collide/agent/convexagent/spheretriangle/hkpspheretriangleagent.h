#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/util/linearcast/hkpiterativelinearcastagent.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"
#include "havok/physics2012/collide/util/hkpcollidetriangleutil.h"

class hkContactPoint;
class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollisionAgent;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpFeatureOutput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpSphereTriangleAgent : public hkpIterativeLinearCastAgent {
public:
    enum ClosestPointResult {
        ST_CP_MISS,
        ST_CP_FACE,
        ST_CP_EDGE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpSphereTriangleAgent);
    static void initAgentFunc(hkpCollisionDispatcher::AgentFuncs &);
    static void initAgentFuncInverse(hkpCollisionDispatcher::AgentFuncs &);
    static void registerAgent(hkpCollisionDispatcher *);
    static void registerAgent2(hkpCollisionDispatcher *);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    virtual void cleanup(hkpConstraintOwner &);
protected:
    hkpSphereTriangleAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createSphereTriangleAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createTriangleSphereAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
public:
    static ClosestPointResult getClosestPoint(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCollideTriangleUtil::ClosestPointTriangleCache &, hkContactPoint &);
    static ClosestPointResult getClosestPointInl(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCollideTriangleUtil::ClosestPointTriangleCache &, hkContactPoint &, hkpFeatureOutput *);
    unsigned short m_contactPointId;
    hkpCollideTriangleUtil::ClosestPointTriangleCache m_closestPointTriangleCache;
};
