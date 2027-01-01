#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpbvtreeagent.h"

class hkpCdBody;
class hkpCdPointCollector;
class hkpCollisionAgent;
class hkpCollisionDispatcher;
class hkpContactMgr;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;

class hkpMoppAgent : public hkpBvTreeAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    static hkpCollisionAgent *createBvBvAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
protected:
    hkpMoppAgent(hkpContactMgr *);
};
