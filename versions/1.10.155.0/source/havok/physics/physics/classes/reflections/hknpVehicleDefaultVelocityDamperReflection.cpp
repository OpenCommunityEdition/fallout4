#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpvehicledefaultvelocitydamper.h"

extern hkClass hknpVehicleDefaultVelocityDamperClass;

const hkClass &hknpVehicleDefaultVelocityDamper::staticClass() {
    return hknpVehicleDefaultVelocityDamperClass;
}
