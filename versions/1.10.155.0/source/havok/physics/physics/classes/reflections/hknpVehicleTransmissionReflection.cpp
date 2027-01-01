#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"

extern const hkClass hknpVehicleTransmissionClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hknpVehicleTransmissionClass(
    "hknpVehicleTransmission",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleTransmission),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleTransmission::staticClass() {
    return hknpVehicleTransmissionClass;
}
