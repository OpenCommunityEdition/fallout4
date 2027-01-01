#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/brake/hknpvehiclebrake.h"

extern const hkClass hknpVehicleBrakeClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hknpVehicleBrakeClass(
    "hknpVehicleBrake",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleBrake),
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

const hkClass &hknpVehicleBrake::staticClass() {
    return hknpVehicleBrakeClass;
}
