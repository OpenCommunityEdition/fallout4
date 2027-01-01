#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"

class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollidable;
class hkpCollisionDispatcher;
class hkpConstraintOwner;
class hkpContactMgr;
class hkpPhantomCallbackShape;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpPhantomAgent : public hkpCollisionAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpPhantomAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    virtual void getPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    static void staticGetPenetrations(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void getClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    static void staticGetClosestPoints(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    virtual void linearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    virtual void cleanup(hkpConstraintOwner &);
protected:
    hkpPhantomAgent(const hkpCdBody &, const hkpCdBody &, hkpContactMgr *);
    static hkpCollisionAgent *createPhantomAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createNoPhantomAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    const hkpCollidable *m_collidableA;
    const hkpCollidable *m_collidableB;
    hkpPhantomCallbackShape *m_shapeA;
    hkpPhantomCallbackShape *m_shapeB;
    hkcdShapeType::ShapeTypeEnum m_bodyTypeA;
    hkcdShapeType::ShapeTypeEnum m_bodyTypeB;
};
