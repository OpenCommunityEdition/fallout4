#include "havok/cloth/setup/constraint/boneplanes/hclboneplanessetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclConstraintSetType hclBonePlanesSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_BONE_PLANES;
}

hclBonePlanesSetupObject::PerParticlePlane::PerParticlePlane(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                             m_transformName(aFinishLoadedObjectFlag),
                                                             m_particles(aFinishLoadedObjectFlag),
                                                             m_allowedDistance(aFinishLoadedObjectFlag),
                                                             m_stiffness(aFinishLoadedObjectFlag) {}

hclBonePlanesSetupObject::GlobalPlane::GlobalPlane(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                   m_transformName(aFinishLoadedObjectFlag), m_particles(aFinishLoadedObjectFlag),
                                                   m_allowedPenetration(aFinishLoadedObjectFlag), m_stiffness(aFinishLoadedObjectFlag) {}

hclBonePlanesSetupObject::PerParticleAngle::PerParticleAngle(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                             m_transformName(aFinishLoadedObjectFlag),
                                                             m_particlesMaxAngle(aFinishLoadedObjectFlag),
                                                             m_particlesMinAngle(aFinishLoadedObjectFlag),
                                                             m_minAngle(aFinishLoadedObjectFlag), m_maxAngle(aFinishLoadedObjectFlag),
                                                             m_stiffness(aFinishLoadedObjectFlag) {}
