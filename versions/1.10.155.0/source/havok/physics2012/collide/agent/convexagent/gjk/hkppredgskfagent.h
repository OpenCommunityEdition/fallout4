#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/convexagent/gjk/hkpgskfagent.h"

class hkpCdBody;
class hkpCollisionAgent;
class hkpCollisionDispatcher;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpPredGskfAgent : public hkpGskfAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpPredGskfAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    virtual void processCollision(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    static hkpCollisionAgent *createPredGskfAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    hkpPredGskfAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
};
