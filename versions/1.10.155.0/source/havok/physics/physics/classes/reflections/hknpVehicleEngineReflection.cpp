#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/engine/hknpvehicleengine.h"

extern const hkClass hknpVehicleEngineClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hknpVehicleEngineClass(
    "hknpVehicleEngine",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleEngine),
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

const hkClass &hknpVehicleEngine::staticClass() {
    return hknpVehicleEngineClass;
}
