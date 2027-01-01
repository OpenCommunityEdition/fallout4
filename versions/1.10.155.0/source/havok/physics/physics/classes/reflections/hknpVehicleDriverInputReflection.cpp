#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

extern const hkClass hknpVehicleDriverInputStatusClass;
extern const hkClass hknpVehicleDriverInputClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hknpVehicleDriverInputClass(
    "hknpVehicleDriverInput",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleDriverInput),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDriverInput::staticClass() {
    return hknpVehicleDriverInputClass;
}

const hkClass hknpVehicleDriverInputStatusClass(
    "hknpVehicleDriverInputStatus",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleDriverInputStatus),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDriverInputStatus::staticClass() {
    return hknpVehicleDriverInputStatusClass;
}
