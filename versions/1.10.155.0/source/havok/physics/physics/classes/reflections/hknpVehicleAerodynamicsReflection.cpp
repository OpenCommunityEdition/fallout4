#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"

extern hkClass hknpVehicleAerodynamicsClass;

const hkClass &hknpVehicleAerodynamics::staticClass() {
    return hknpVehicleAerodynamicsClass;
}
