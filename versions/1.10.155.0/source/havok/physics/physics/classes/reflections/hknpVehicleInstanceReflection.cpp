#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"

extern hkClass hknpVehicleInstanceWheelInfoClass;
extern hkClass hknpVehicleInstanceClass;

const hkClass &hknpVehicleInstance::WheelInfo::staticClass() {
    return hknpVehicleInstanceWheelInfoClass;
}

const hkClass &hknpVehicleInstance::staticClass() {
    return hknpVehicleInstanceClass;
}
