#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/util/linearcast/hkpiterativelinearcastagent.h"
#include "havok/physics2012/internal/collide/gjk/hkpgskcache.h"

class hkBool;
class hkTransformf;
class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpConstraintOwner;
class hkpContactMgr;
class hkpGsk;
struct hkpCollisionInput;
struct hkpExtendedGskOut;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpGskBaseAgent : public hkpIterativeLinearCastAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpGskBaseAgent);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    virtual void cleanup(hkpConstraintOwner &);
private:
    hkpGskBaseAgent(hkpContactMgr *);
public:
    hkpGskBaseAgent(const hkpCdBody &, const hkpCdBody &, hkpContactMgr *);
protected:
    hkBool _getClosestPoint(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpExtendedGskOut &);
    static void calcSeparatingNormal(const hkpCdBody &, const hkpCdBody &, float, hkpGsk &, hkVector4f &);
    hkBool getClosestPoint(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpExtendedGskOut &);
    static hkBool staticGetClosestPoint(const hkpCdBody &, const hkpCdBody &, const hkTransformf &, const hkpCollisionInput &, hkpGskCache &, hkpExtendedGskOut &);
    virtual void invalidateTim(const hkpCollisionInput &);
    virtual void warpTime(float, float, const hkpCollisionInput &);
    virtual ~hkpGskBaseAgent() {}
    hkpGskCache m_cache;
    float m_timeOfSeparatingNormal;
    float m_allowedPenetration;
    hkVector4f m_separatingNormal;
};
