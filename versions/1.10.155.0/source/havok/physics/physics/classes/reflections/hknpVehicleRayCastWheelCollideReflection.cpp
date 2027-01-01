#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpvehicleraycastwheelcollide.h"

extern hkClass hknpVehicleRayCastWheelCollideClass;

const hkClass &hknpVehicleRayCastWheelCollide::staticClass() {
    return hknpVehicleRayCastWheelCollideClass;
}
