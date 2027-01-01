#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/steering/default/hknpvehicledefaultsteering.h"

extern hkClass hknpVehicleDefaultSteeringClass;

const hkClass &hknpVehicleDefaultSteering::staticClass() {
    return hknpVehicleDefaultSteeringClass;
}
