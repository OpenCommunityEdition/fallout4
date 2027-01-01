#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/default/hknpvehicledefaultanalogdriverinput.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"

hknpVehicleDefaultAnalogDriverInput::hknpVehicleDefaultAnalogDriverInput() : m_slopeChangePointX(0.0f), m_initialSlope(0.0f),
                                                                         m_deadZone(0.0f) {
    m_autoReverse = false;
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
