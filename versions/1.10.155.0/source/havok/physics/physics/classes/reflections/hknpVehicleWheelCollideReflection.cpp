#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"

extern hkClass hknpVehicleWheelCollideClass;

const hkClass &hknpVehicleWheelCollide::staticClass() {
    return hknpVehicleWheelCollideClass;
}
