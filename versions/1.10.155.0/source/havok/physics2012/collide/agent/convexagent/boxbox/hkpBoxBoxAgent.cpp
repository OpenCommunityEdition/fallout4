#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/convexagent/boxbox/hkpboxboxagent.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/physics2012/collide/agent/util/linearcast/hkpiterativelinearcastagent.h"
#include "havok/physics2012/collide/boxbox/hkpboxboxcontactpoint.h"
#include "havok/physics2012/collide/boxbox/hkpboxboxmanifold.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"

void hkpBoxBoxAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    for (int i = 0; i < m_manifold.m_numPoints; ++i)
        m_contactMgr->removeContactPointImpl(m_manifold.m_contactPoints[i].m_contactPointId, arConstraintOwner);
    delete this;
}

void hkpBoxBoxAgent::getClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                      hkpCdPointCollector &arCdPointCollector) {
    staticGetClosestPoints(arCdBody, arCdBody2, arCollisionInput, arCdPointCollector);
}

void hkpBoxBoxAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                     hkpCdBodyPairCollector &arCdBodyPairCollector) {
    staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput, arCdBodyPairCollector);
}
