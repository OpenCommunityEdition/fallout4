#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/steering/default/hknpvehicledefaultsteering.h"
#include "havok/physics/physics/extensions/vehicle/steering/hknpvehiclesteering.h"
#include "havok/source/common/base/container/array/hkarray.h"

hknpVehicleDefaultSteering::hknpVehicleDefaultSteering() {
    m_maxSteeringAngle = 0.0f;
    m_maxSpeedFullSteeringAngle = 0.0f;
}

void hknpVehicleDefaultSteering::calcSteering(float afValue, const hknpVehicleInstance *apHknpVehicleInstance,
                                              const hknpVehicleDriverInput::FilteredDriverInputOutput &arFilteredDriverInputOutput,
                                              hknpVehicleSteering::SteeringAnglesOutput &arSteeringAnglesOutput) {
    calcMainSteeringAngle(afValue, apHknpVehicleInstance, arFilteredDriverInputOutput, arSteeringAnglesOutput);
    for (int i = 0; i < m_doesWheelSteer.getSize(); ++i) {
        if (m_doesWheelSteer[i])
            arSteeringAnglesOutput.m_wheelsSteeringAngle[i] = arSteeringAnglesOutput.m_mainSteeringAngle;
        else
            arSteeringAnglesOutput.m_wheelsSteeringAngle[i] = 0.0f;
    }
}
