#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpbvcompressedmeshagent.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpbvtreeagent.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"

hkpBvCompressedMeshAgent::hkpBvCompressedMeshAgent(hkpContactMgr *apContactMgr) : hkpBvTreeAgent(apContactMgr) {}

hkpCollisionAgent *hkpBvCompressedMeshAgent::createShapeVsStaticMeshAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                                          const hkpCollisionInput &arCollisionInput,
                                                                          hkpContactMgr *apContactMgr) {
    return new hkpBvCompressedMeshAgent(apContactMgr);
}

hkpCollisionAgent *hkpBvCompressedMeshAgent::createStaticMeshVsShapeAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                                          const hkpCollisionInput &arCollisionInput,
                                                                          hkpContactMgr *apContactMgr) {
    return new hkpBvCompressedMeshAgent(apContactMgr);
}

void hkpBvCompressedMeshAgent::linearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                          const hkpLinearCastCollisionInput &arLinearCastCollisionInput,
                                          hkpCdPointCollector &arCdPointCollector, hkpCdPointCollector *apCdPointCollector) {
    staticLinearCast(arCdBody, arCdBody2, arLinearCastCollisionInput, arCdPointCollector, apCdPointCollector);
}
