#include "havok/common/base/container/array/hkarray.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/deprecated/multisphere/hkpmultisphereagent.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpCollisionAgent *hkpMultiSphereAgent::createListAAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                         const hkpCollisionInput &arCollisionInput, hkpContactMgr *apContactMgr) {
    return new hkpMultiSphereAgent(arCdBody, arCdBody2, arCollisionInput, apContactMgr);
}

void hkpMultiSphereAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    for (int i = 0; i < m_agents.getSize(); ++i)
        m_agents[i].m_agent->cleanup(arConstraintOwner);
    delete this;
}
