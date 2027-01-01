#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/default/hknpvehicledefaultanalogdriverinput.h"

extern hkClass hknpVehicleDriverInputAnalogStatusClass;
extern hkClass hknpVehicleDefaultAnalogDriverInputClass;

const hkClass &hknpVehicleDefaultAnalogDriverInput::staticClass() {
    return hknpVehicleDefaultAnalogDriverInputClass;
}

const hkClass &hknpVehicleDriverInputAnalogStatus::staticClass() {
    return hknpVehicleDriverInputAnalogStatusClass;
}
