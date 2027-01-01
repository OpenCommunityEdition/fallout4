#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpvehicleraycastwheelcollide.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpVehicleRayCastWheelCollide::init(const hknpVehicleInstance *apHknpVehicleInstance) {}

hknpVehicleRayCastWheelCollide::~hknpVehicleRayCastWheelCollide() {}

void hknpVehicleRayCastWheelCollide::updateBeforeCollisionDetection(const hknpVehicleInstance *apHknpVehicleInstance) {}

void hknpVehicleRayCastWheelCollide::addToWorld(hknpWorld *apHknpWorld) {}

void hknpVehicleRayCastWheelCollide::removeFromWorld() {}

void hknpVehicleRayCastWheelCollide::setCollisionFilterInfo(unsigned int auiValue) {
    m_wheelCollisionFilterInfo = auiValue;
}
