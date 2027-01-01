#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/default/hknpvehicledefaultanalogdriverinput.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"

hknpVehicleDefaultAnalogDriverInput::hknpVehicleDefaultAnalogDriverInput() : m_slopeChangePointX(0.0f), m_initialSlope(0.0f),
                                                                         m_deadZone(0.0f) {
    m_autoReverse = false;
}

hknpVehicleDriverInputStatus *hknpVehicleDriverInputAnalogStatus::clone() const {
    hknpVehicleDriverInputAnalogStatus *pHknpVehicleDriverInputAnalogStatus = new hknpVehicleDriverInputAnalogStatus;
    pHknpVehicleDriverInputAnalogStatus->m_positionX = m_positionX;
    pHknpVehicleDriverInputAnalogStatus->m_positionY = m_positionY;
    pHknpVehicleDriverInputAnalogStatus->m_handbrakeButtonPressed = m_handbrakeButtonPressed;
    pHknpVehicleDriverInputAnalogStatus->m_reverseButtonPressed = m_reverseButtonPressed;
    return pHknpVehicleDriverInputAnalogStatus;
}

float hknpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float afValue, const hknpVehicleInstance *apHknpVehicleInstance,
                                                                const hknpVehicleDriverInputAnalogStatus *apHknpVehicleDriverInputAnalogStatus, hknpVehicleDriverInput::FilteredDriverInputOutput &arFilteredDriverInputOutput) const {
    float fValue = apHknpVehicleInstance->m_isReversing && m_autoReverse ? -apHknpVehicleDriverInputAnalogStatus->m_positionY :
        apHknpVehicleDriverInputAnalogStatus->m_positionY;
    if (!m_autoReverse && apHknpVehicleInstance->m_isReversing)
        return 1.0f;
    if (fValue > 0.0f)
        return 0.0f;
    return fValue * -1.0f;
}

float hknpVehicleDefaultAnalogDriverInput::calcBrakeInput(float afValue, const hknpVehicleInstance *apHknpVehicleInstance,
                                                          const hknpVehicleDriverInputAnalogStatus *apHknpVehicleDriverInputAnalogStatus,
                                                          hknpVehicleDriverInput::FilteredDriverInputOutput &arFilteredDriverInputOutput) const {
    float fValue = apHknpVehicleInstance->m_isReversing && m_autoReverse ? -apHknpVehicleDriverInputAnalogStatus->m_positionY :
        apHknpVehicleDriverInputAnalogStatus->m_positionY;
    if (fValue < 0.0f)
        return 0.0f;
    return fValue;
}

void hknpVehicleDefaultAnalogDriverInput::calcDriverInput(float deltaTime, const hknpVehicleInstance *vehicle,
    const hknpVehicleDriverInputStatus *deviceStatus, hknpVehicleDriverInput::FilteredDriverInputOutput &filteredInputOut) {
    filteredInputOut.m_acceleratorPedalInput = calcAcceleratorInput(deltaTime, vehicle,
        static_cast<const hknpVehicleDriverInputAnalogStatus *>(deviceStatus), filteredInputOut);
    filteredInputOut.m_brakePedalInput = calcBrakeInput(deltaTime, vehicle,
        static_cast<const hknpVehicleDriverInputAnalogStatus *>(deviceStatus), filteredInputOut);
    filteredInputOut.m_steeringWheelInput = calcSteeringInput(deltaTime, vehicle,
        static_cast<const hknpVehicleDriverInputAnalogStatus *>(deviceStatus), filteredInputOut);
    filteredInputOut.m_handbrakeOn = static_cast<const hknpVehicleDriverInputAnalogStatus *>(deviceStatus)->m_handbrakeButtonPressed;
    filteredInputOut.m_tryingToReverse = calcTryingToReverse(deltaTime, vehicle,
        static_cast<const hknpVehicleDriverInputAnalogStatus *>(deviceStatus), filteredInputOut);
}
