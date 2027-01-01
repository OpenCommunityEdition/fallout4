#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"

extern const hkClass hknpVehicleAerodynamicsClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hknpVehicleAerodynamicsClass(
    "hknpVehicleAerodynamics",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleAerodynamics),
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

const hkClass &hknpVehicleAerodynamics::staticClass() {
    return hknpVehicleAerodynamicsClass;
}
