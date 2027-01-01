#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"

extern hkClass hknpVehicleDataWheelComponentParamsClass;
extern hkClass hknpVehicleDataClass;

const hkClass &hknpVehicleData::WheelComponentParams::staticClass() {
    return hknpVehicleDataWheelComponentParamsClass;
}

const hkClass &hknpVehicleData::staticClass() {
    return hknpVehicleDataClass;
}
