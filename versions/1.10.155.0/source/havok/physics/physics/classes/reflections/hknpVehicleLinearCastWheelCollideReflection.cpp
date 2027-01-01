#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpvehiclelinearcastwheelcollide.h"

extern hkClass hknpVehicleLinearCastWheelCollideWheelStateClass;
extern hkClass hknpVehicleLinearCastWheelCollideClass;

const hkClass &hknpVehicleLinearCastWheelCollide::WheelState::staticClass() {
    return hknpVehicleLinearCastWheelCollideWheelStateClass;
}

const hkClass &hknpVehicleLinearCastWheelCollide::staticClass() {
    return hknpVehicleLinearCastWheelCollideClass;
}
