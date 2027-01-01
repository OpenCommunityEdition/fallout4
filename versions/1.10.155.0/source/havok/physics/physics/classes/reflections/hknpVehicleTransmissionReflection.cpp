#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"

extern hkClass hknpVehicleTransmissionClass;

const hkClass &hknpVehicleTransmission::staticClass() {
    return hknpVehicleTransmissionClass;
}
