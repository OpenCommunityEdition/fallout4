#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/physics2012/collide/agent/util/null/hkpnullagent.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"

extern hkpNullAgent hkNullAgentInstance;

void hkpNullAgent::staticGetClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                          hkpCdPointCollector &arCdPointCollector) {}

void hkpNullAgent::staticGetPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                         hkpCdBodyPairCollector &arCdBodyPairCollector) {}

void hkpNullAgent::staticLinearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                    const hkpLinearCastCollisionInput &arLinearCastCollisionInput, hkpCdPointCollector &arCdPointCollector,
                                    hkpCdPointCollector *apCdPointCollector) {}

hkpCollisionAgent *hkpNullAgent::createNullAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                 const hkpCollisionInput &arCollisionInput, hkpContactMgr *apContactMgr) {
    return &hkNullAgentInstance;
}

hkpNullAgent *hkpNullAgent::getNullAgent() {
    return &hkNullAgentInstance;
}
