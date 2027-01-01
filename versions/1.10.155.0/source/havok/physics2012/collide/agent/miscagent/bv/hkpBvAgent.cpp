#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"
#include "havok/source/physics2012/collide/agent/miscagent/bv/hkpbvagent.h"

hkpCollisionAgent *hkpBvAgent::createBvShapeAgent(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                                  const hkpCollisionInput &arCollisionInput, hkpContactMgr *apContactMgr) {
    return new hkpBvAgent(arCdBody, arCdBody2, arCollisionInput, apContactMgr);
}

void hkpBvAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    m_boundingVolumeAgent->cleanup(arConstraintOwner);
    if (m_childAgent) {
        m_childAgent->cleanup(arConstraintOwner);
        m_childAgent = 0;
    }
    delete this;
}

void hkpBvAgent::invalidateTim(const hkpCollisionInput &arCollisionInput) {
    m_boundingVolumeAgent->invalidateTim(arCollisionInput);
    if (m_childAgent)
        m_childAgent->invalidateTim(arCollisionInput);
}

void hkpBvAgent::warpTime(float afValue, float afValue2, const hkpCollisionInput &arCollisionInput) {
    m_boundingVolumeAgent->warpTime(afValue, afValue2, arCollisionInput);
    if (m_childAgent)
        m_childAgent->warpTime(afValue, afValue2, arCollisionInput);
}

void hkpBvAgent::removePoint(unsigned short ausValue) {
    if (m_childAgent)
        m_childAgent->removePoint(ausValue);
}

void hkpBvAgent::commitPotential(unsigned short ausValue) {
    if (m_childAgent)
        m_childAgent->commitPotential(ausValue);
}

void hkpBvAgent::createZombie(unsigned short ausValue) {
    if (m_childAgent)
        m_childAgent->createZombie(ausValue);
}
