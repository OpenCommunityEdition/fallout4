#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/suspension/default/hknpvehicledefaultsuspension.h"

extern hkClass hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass;
extern hkClass hknpVehicleDefaultSuspensionClass;

const hkClass &hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters::staticClass() {
    return hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass;
}

const hkClass &hknpVehicleDefaultSuspension::staticClass() {
    return hknpVehicleDefaultSuspensionClass;
}
