#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/transmission/default/hknpvehicledefaulttransmission.h"

extern hkClass hknpVehicleDefaultTransmissionClass;

const hkClass &hknpVehicleDefaultTransmission::staticClass() {
    return hknpVehicleDefaultTransmissionClass;
}
