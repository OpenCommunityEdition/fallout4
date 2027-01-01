#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"

extern hkClass hknpVehicleSuspensionSuspensionWheelParametersClass;
extern hkClass hknpVehicleSuspensionClass;

const hkClass &hknpVehicleSuspension::SuspensionWheelParameters::staticClass() {
    return hknpVehicleSuspensionSuspensionWheelParametersClass;
}

const hkClass &hknpVehicleSuspension::staticClass() {
    return hknpVehicleSuspensionClass;
}
