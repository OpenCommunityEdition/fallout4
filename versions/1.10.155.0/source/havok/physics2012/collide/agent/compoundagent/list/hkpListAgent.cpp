#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/compoundagent/list/hkplistagent.h"
#include "havok/physics2012/collide/agent/compoundagent/shapecollection/hkpshapecollectionagent.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/physics2012/collide/agent/util/symmetric/hkpsymmetricagentlinearcast.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"

hkpCollisionAgent *hkpListAgent::createListBAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                  const hkpCollisionInput &arCollisionInput, hkpContactMgr *apContactMgr) {
    return new hkpListAgent(arCdBody, arCdBody2, arCollisionInput, apContactMgr);
}

void hkpListAgent::staticGetClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                          hkpCdPointCollector &arCdPointCollector) {
    hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticGetClosestPoints(arCdBody, arCdBody2, arCollisionInput, arCdPointCollector);
}

void hkpListAgent::staticLinearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                    const hkpLinearCastCollisionInput &arLinearCastCollisionInput, hkpCdPointCollector &arCdPointCollector,
                                    hkpCdPointCollector *apCdPointCollector) {
    hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticLinearCast(arCdBody, arCdBody2, arLinearCastCollisionInput,
        arCdPointCollector, apCdPointCollector);
}

void hkpListAgent::getClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                    hkpCdPointCollector &arCdPointCollector) {
    staticGetClosestPoints(arCdBody, arCdBody2, arCollisionInput, arCdPointCollector);
}

void hkpListAgent::linearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                              const hkpLinearCastCollisionInput &arLinearCastCollisionInput, hkpCdPointCollector &arCdPointCollector,
                              hkpCdPointCollector *apCdPointCollector) {
    staticLinearCast(arCdBody, arCdBody2, arLinearCastCollisionInput, arCdPointCollector, apCdPointCollector);
}

void hkpListAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                   hkpCdBodyPairCollector &arCdBodyPairCollector) {
    staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput, arCdBodyPairCollector);
}

void hkpListAgent::staticGetPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                         hkpCdBodyPairCollector &arCdBodyPairCollector) {
    hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent>::staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput,
        arCdBodyPairCollector);
}
