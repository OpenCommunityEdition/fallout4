#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/steering/hknpvehiclesteering.h"

extern const hkClass hknpVehicleSteeringClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hknpVehicleSteeringClass(
    "hknpVehicleSteering",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleSteering),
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

const hkClass &hknpVehicleSteering::staticClass() {
    return hknpVehicleSteeringClass;
}
