#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/convexagent/spherecapsule/hkpspherecapsuleagent.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/util/linearcast/hkpiterativelinearcastagent.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"

void hkpSphereCapsuleAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    if (m_contactPointId != 0xFFFF)
        m_contactMgr->removeContactPointImpl(m_contactPointId, arConstraintOwner);
    delete this;
}

void hkpSphereCapsuleAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                            const hkpCollisionInput &arCollisionInput, hkpCdBodyPairCollector &arCdBodyPairCollector) {
    staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput, arCdBodyPairCollector);
}
