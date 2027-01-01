#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/default/hknpvehicledefaultanalogdriverinput.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

hknpVehicleDefaultAnalogDriverInput::hknpVehicleDefaultAnalogDriverInput() : m_slopeChangePointX(0.0f), m_initialSlope(0.0f), m_deadZone(0.0f) {
    m_autoReverse = false;
}
