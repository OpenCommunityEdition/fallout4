#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"

extern hkClass hknpVehicleBrakeClass;

const hkClass &hknpVehicleBrake::staticClass() {
    return hknpVehicleBrakeClass;
}
