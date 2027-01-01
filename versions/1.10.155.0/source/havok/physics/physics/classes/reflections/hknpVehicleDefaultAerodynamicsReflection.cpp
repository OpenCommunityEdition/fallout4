#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpvehicledefaultaerodynamics.h"

extern hkClass hknpVehicleDefaultAerodynamicsClass;

const hkClass &hknpVehicleDefaultAerodynamics::staticClass() {
    return hknpVehicleDefaultAerodynamicsClass;
}
