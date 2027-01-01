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
struct hkpCdPoint;
struct hkpCollisionInput;
struct hkpFeatureOutput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpCapsuleTriangleAgent : public hkpIterativeLinearCastAgent {
public:
    enum ClosestPointResult {
        ST_CP_MISS,
        ST_CP_HIT,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpCapsuleTriangleAgent);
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
    hkpCapsuleTriangleAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createCapsuleTriangleAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createTriangleCapsuleAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
private:
    static void getClosestPointsPublic(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCollideTriangleUtil::PointTriangleDistanceCache &, int, hkContactPoint *);
    static void getClosestPointsInl(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCollideTriangleUtil::PointTriangleDistanceCache &, int, hkContactPoint *, hkpFeatureOutput *);
    static ClosestPointResult getClosestPointInternal(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCollideTriangleUtil::PointTriangleDistanceCache &, hkpCdPoint &);
public:
    static ClosestPointResult getClosestPoint(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCollideTriangleUtil::PointTriangleDistanceCache &, hkContactPoint &);
protected:
    unsigned short m_contactPointId[3];
    hkpCollideTriangleUtil::PointTriangleDistanceCache m_triangleCache;
};
