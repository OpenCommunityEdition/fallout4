#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/brake/default/hknpvehicledefaultbrake.h"

extern hkClass hknpVehicleDefaultBrakeWheelBrakingPropertiesClass;
extern hkClass hknpVehicleDefaultBrakeClass;

const hkClass &hknpVehicleDefaultBrake::WheelBrakingProperties::staticClass() {
    return hknpVehicleDefaultBrakeWheelBrakingPropertiesClass;
}

const hkClass &hknpVehicleDefaultBrake::staticClass() {
    return hknpVehicleDefaultBrakeClass;
}
