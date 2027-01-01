#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpbvtreeagent.h"
#include "havok/physics2012/collide/agent/compoundagent/bvtree/hkpbvtreeagent.local.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"

hkBool hkpBvTreeAgent::getUseAabbCaching() {
    return m_useAabbCaching;
}

void hkpBvTreeAgent::setUseAabbCaching(hkBool aBool) {
    m_useAabbCaching = aBool;
}

hkpCollisionAgent *hkpBvTreeAgent::createShapeBvAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                      const hkpCollisionInput &arCollisionInput, hkpContactMgr *apContactMgr) {
    return new hkpBvTreeAgent(apContactMgr);
}

const hkpShapeContainer *hkAgentDispatchUtilHelper::getShapeContainerB() {
    return m_container;
}

void hkpBvTreeAgent::linearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                const hkpLinearCastCollisionInput &arLinearCastCollisionInput, hkpCdPointCollector &arCdPointCollector,
                                hkpCdPointCollector *apCdPointCollector) {
    staticLinearCast(arCdBody, arCdBody2, arLinearCastCollisionInput, arCdPointCollector, apCdPointCollector);
}

void hkpBvTreeAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                     hkpCdBodyPairCollector &arCdBodyPairCollector) {
    staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput, arCdBodyPairCollector);
}

void hkpBvTreeAgent::getClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                      hkpCdPointCollector &arCdPointCollector) {
    staticGetClosestPoints(arCdBody, arCdBody2, arCollisionInput, arCdPointCollector);
}
