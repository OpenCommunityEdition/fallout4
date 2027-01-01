#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/convexagent/gjk/hkpgskbaseagent.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"
#include "havok/physics2012/internal/collide/gjk/gskmanifold/hkpgskmanifold.h"

class hkpCdBody;
class hkpCollisionAgent;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpGskfAgent : public hkpGskBaseAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpGskfAgent);
    static void initAgentFunc(hkpCollisionDispatcher::AgentFuncs &);
    static void registerAgent(hkpCollisionDispatcher *);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual void cleanup(hkpConstraintOwner &);
    virtual void removePoint(unsigned short);
    virtual void commitPotential(unsigned short);
    virtual void createZombie(unsigned short);
protected:
    hkpGskfAgent(const hkpCdBody &, const hkpCdBody &, hkpContactMgr *);
    virtual ~hkpGskfAgent() {}
    void processCollisionNoTim(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, int, hkpProcessCollisionOutput &);
public:
    static hkpCollisionAgent *createGskfAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    hkpGskManifold m_manifold;
};
