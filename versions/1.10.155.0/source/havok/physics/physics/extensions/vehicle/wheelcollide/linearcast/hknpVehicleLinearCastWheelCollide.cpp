#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpvehiclelinearcastwheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpVehicleLinearCastWheelCollide::updateBeforeCollisionDetection(const hknpVehicleInstance *apHknpVehicleInstance) {
    int iSize = m_wheelStates.getSize();
    for (unsigned char i = 0; i < iSize; ++i)
        updateWheelState(apHknpVehicleInstance, i);
}

void hknpVehicleLinearCastWheelCollide::addToWorld(hknpWorld *apHknpWorld) {}

void hknpVehicleLinearCastWheelCollide::removeFromWorld() {}

void hknpVehicleLinearCastWheelCollide::setCollisionFilterInfo(unsigned int auiValue) {}

void hknpVehicleLinearCastWheelCollide::wheelCollideCallback(const hknpVehicleInstance *apHknpVehicleInstance, unsigned char aucValue,
                                                             hknpVehicleWheelCollide::CollisionDetectionWheelOutput &arCollisionDetectionWheelOutput) {
    centerWheelContactPoint(apHknpVehicleInstance, aucValue, arCollisionDetectionWheelOutput);
}
