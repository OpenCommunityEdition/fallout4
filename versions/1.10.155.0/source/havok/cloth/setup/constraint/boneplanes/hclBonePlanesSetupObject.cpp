#include "havok/cloth/setup/constraint/boneplanes/hclboneplanessetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclConstraintSetType hclBonePlanesSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_BONE_PLANES;
}

hclBonePlanesSetupObject::PerParticlePlane::PerParticlePlane(hkFinishLoadedObjectFlag flag) :
    m_transformName(flag),
    m_particles(flag),
    m_allowedDistance(flag),
    m_stiffness(flag) {
}

hclBonePlanesSetupObject::GlobalPlane::GlobalPlane(hkFinishLoadedObjectFlag flag) :
    m_transformName(flag),
    m_particles(flag),
    m_allowedPenetration(flag),
    m_stiffness(flag) {
}

hclBonePlanesSetupObject::PerParticleAngle::PerParticleAngle(hkFinishLoadedObjectFlag flag) :
    m_transformName(flag),
    m_particlesMaxAngle(flag),
    m_particlesMinAngle(flag),
    m_minAngle(flag),
    m_maxAngle(flag),
    m_stiffness(flag) {
}

hclBonePlanesSetupObject::~hclBonePlanesSetupObject() {
}
