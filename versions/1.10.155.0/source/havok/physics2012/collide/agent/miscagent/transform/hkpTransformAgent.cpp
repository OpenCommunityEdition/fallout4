#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/miscagent/transform/hkptransformagent.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

void hkpTransformAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    m_childAgent->cleanup(arConstraintOwner);
    delete this;
}

void hkpTransformAgent::invalidateTim(const hkpCollisionInput &arCollisionInput) {
    m_childAgent->invalidateTim(arCollisionInput);
}

void hkpTransformAgent::warpTime(float afValue, float afValue2, const hkpCollisionInput &arCollisionInput) {
    m_childAgent->warpTime(afValue, afValue2, arCollisionInput);
}

void hkpTransformAgent::removePoint(unsigned short ausValue) {
    m_childAgent->removePoint(ausValue);
}

void hkpTransformAgent::commitPotential(unsigned short ausValue) {
    m_childAgent->commitPotential(ausValue);
}

void hkpTransformAgent::createZombie(unsigned short ausValue) {
    m_childAgent->createZombie(ausValue);
}
