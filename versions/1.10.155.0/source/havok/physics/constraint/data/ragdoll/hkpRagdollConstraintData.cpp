#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"

void hkpRagdollConstraintData::setMaxFrictionTorque(float afValue) {
    m_atoms.m_angFriction.m_maxFrictionTorque = afValue;
}
