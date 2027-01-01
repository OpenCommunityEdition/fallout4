#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/steering/hknpvehiclesteering.h"

extern hkClass hknpVehicleSteeringClass;

const hkClass &hknpVehicleSteering::staticClass() {
    return hknpVehicleSteeringClass;
}
