#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpbvtreeagent.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpstaticcompoundagent.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"

hkpStaticCompoundAgent::hkpStaticCompoundAgent(hkpContactMgr *apContactMgr) : hkpBvTreeAgent(apContactMgr) {}

hkpCollisionAgent *hkpStaticCompoundAgent::createShapeVsStaticCompoundAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                                            const hkpCollisionInput &arCollisionInput,
                                                                            hkpContactMgr *apContactMgr) {
    return new hkpStaticCompoundAgent(apContactMgr);
}

hkpCollisionAgent *hkpStaticCompoundAgent::createStaticCompoundVsShapeAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                                            const hkpCollisionInput &arCollisionInput,
                                                                            hkpContactMgr *apContactMgr) {
    return new hkpStaticCompoundAgent(apContactMgr);
}

hkpCollisionAgent *hkpStaticCompoundAgent::createStaticCompoundVsStaticCompoundAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                                                     const hkpCollisionInput &arCollisionInput,
                                                                                     hkpContactMgr *apContactMgr) {
    return new hkpStaticCompoundAgent(apContactMgr);
}

void hkpStaticCompoundAgent::linearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                        const hkpLinearCastCollisionInput &arLinearCastCollisionInput,
                                        hkpCdPointCollector &arCdPointCollector, hkpCdPointCollector *apCdPointCollector) {
    staticLinearCast(arCdBody, arCdBody2, arLinearCastCollisionInput, arCdPointCollector, apCdPointCollector);
}
