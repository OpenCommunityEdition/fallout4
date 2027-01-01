#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"

void hknpVehicleInstance::updateDriverInput(float afValue, hknpVehicleDriverInput::FilteredDriverInputOutput &arFilteredDriverInputOutput) {
    arFilteredDriverInputOutput.m_tryingToReverse = m_tryingToReverse;
    m_driverInput->calcDriverInput(afValue, this, m_deviceStatus, arFilteredDriverInputOutput);
    m_tryingToReverse = arFilteredDriverInputOutput.m_tryingToReverse;
}

void hknpVehicleInstance::updateTransmission(float afValue, hknpVehicleTransmission::TransmissionOutput &arTransmissionOutput) {
    arTransmissionOutput.m_numWheelsTramsmittedTorque = m_data->m_numWheels;
    arTransmissionOutput.m_isReversing = m_isReversing;
    arTransmissionOutput.m_currentGear = m_currentGear;
    arTransmissionOutput.m_delayed = m_delayed;
    arTransmissionOutput.m_clutchDelayCountdown = m_clutchDelayCountdown;
    m_transmission->calcTransmission(afValue, this, arTransmissionOutput);
    m_isReversing = arTransmissionOutput.m_isReversing;
    m_currentGear = arTransmissionOutput.m_currentGear;
    m_delayed = arTransmissionOutput.m_delayed;
    m_clutchDelayCountdown = arTransmissionOutput.m_clutchDelayCountdown;
}

void hknpVehicleInstance::updateSuspension(float afValue,
                                           const hknpVehicleWheelCollide::CollisionDetectionWheelOutput *apCollisionDetectionWheelOutput,
                                           hkArray<float, hkContainerHeapAllocator> &arArray) {
    m_suspension->calcSuspension(afValue, this, apCollisionDetectionWheelOutput, &arArray[0]);
}

void hknpVehicleInstance::updateAerodynamics(float afValue, hknpVehicleAerodynamics::AerodynamicsDragOutput &arAerodynamicsDragOutput) {
    m_aerodynamics->calcAerodynamics(afValue, this, arAerodynamicsDragOutput);
}

float hknpVehicleInstance::calcRPM() const {
    return m_rpm;
}

void hknpVehicleInstance::onActionAdded(hknpActionManager *apHknpActionManager) {
    m_wheelCollide->addToWorld(apHknpActionManager->getWorld());
}

void hknpVehicleInstance::onActionRemoved(hknpActionManager *apHknpActionManager) {
    m_wheelCollide->removeFromWorld();
}
