#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

extern hkClass hknpVehicleDriverInputStatusClass;
extern hkClass hknpVehicleDriverInputClass;

const hkClass &hknpVehicleDriverInput::staticClass() {
    return hknpVehicleDriverInputClass;
}

const hkClass &hknpVehicleDriverInputStatus::staticClass() {
    return hknpVehicleDriverInputStatusClass;
}
