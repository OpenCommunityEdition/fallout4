#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/hknpvehiclevelocitydamper.h"

extern hkClass hknpVehicleVelocityDamperClass;

const hkClass &hknpVehicleVelocityDamper::staticClass() {
    return hknpVehicleVelocityDamperClass;
}
