#include "havok/cloth/setup/constraint/hclconstraintsetsetupobject.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/simcloth/hclsimclothsetupobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclSimClothSetupObject::PerInstanceCollidable::PerInstanceCollidable(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                     m_collidingParticles(aFinishLoadedObjectFlag),
                                                                     m_drivingBoneName(aFinishLoadedObjectFlag) {}

hclSimClothSetupObject::TransferMotionSetupData::TransferMotionSetupData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                         m_transferMotionTransformSetSetup(aFinishLoadedObjectFlag),
                                                                         m_transferMotionTransformName(aFinishLoadedObjectFlag) {}

void hclSimClothSetupObject::addConstraintSetSetupObject(const hclConstraintSetSetupObject *apHclConstraintSetSetupObject) {
    apHclConstraintSetSetupObject->addReference();
    m_constraintSetSetups.pushBack(apHclConstraintSetSetupObject);
}

int hclSimClothSetupObject::getNumberOfConstraintSetSetupObjects() const {
    return m_constraintSetSetups.getSize();
}

const hclConstraintSetSetupObject *hclSimClothSetupObject::getConstraintSetupObject(int aiValue) const {
    return m_constraintSetSetups[aiValue];
}

const hclSimulationSetupMesh *hclSimClothSetupObject::getSetupMesh() const {
    return m_simulationMesh;
}
