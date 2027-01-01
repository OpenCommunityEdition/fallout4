#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/hknpvehiclevelocitydamper.h"

extern const hkClass hknpVehicleVelocityDamperClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hknpVehicleVelocityDamperClass(
    "hknpVehicleVelocityDamper",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleVelocityDamper),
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

const hkClass &hknpVehicleVelocityDamper::staticClass() {
    return hknpVehicleVelocityDamperClass;
}
