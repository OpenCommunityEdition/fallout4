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

class hkpStaticCompoundAgent : public hkpBvTreeAgent {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpStaticCompoundAgent);
    static void registerAgent(hkpCollisionDispatcher *);
    static hkpCollisionAgent *createShapeVsStaticCompoundAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createStaticCompoundVsShapeAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    static hkpCollisionAgent *createStaticCompoundVsStaticCompoundAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    virtual void linearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    static void staticLinearCast(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
protected:
    hkpStaticCompoundAgent(hkpContactMgr *);
};
