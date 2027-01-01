#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpbvtreeagent.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtreestream/hkpbvtreestreamagent.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"

hkpCollisionAgent *hkpBvTreeStreamAgent::createShapeBvAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                            const hkpCollisionInput &arCollisionInput, hkpContactMgr *apContactMgr) {
    return new hkpBvTreeStreamAgent(arCdBody, arCdBody2, arCollisionInput, apContactMgr);
}

void hkpBvTreeStreamAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                           const hkpCollisionInput &arCollisionInput, hkpCdBodyPairCollector &arCdBodyPairCollector) {
    hkpBvTreeAgent::staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput, arCdBodyPairCollector);
}

void hkpBvTreeStreamAgent::getClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                            const hkpCollisionInput &arCollisionInput, hkpCdPointCollector &arCdPointCollector) {
    hkpBvTreeAgent::staticGetClosestPoints(arCdBody, arCdBody2, arCollisionInput, arCdPointCollector);
}

void hkpBvTreeStreamAgent::linearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                      const hkpLinearCastCollisionInput &arLinearCastCollisionInput,
                                      hkpCdPointCollector &arCdPointCollector, hkpCdPointCollector *apCdPointCollector) {
    hkpBvTreeAgent::staticLinearCast(arCdBody, arCdBody2, arLinearCastCollisionInput, arCdPointCollector, apCdPointCollector);
}
