#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/engine/hknpvehicleengine.h"

extern hkClass hknpVehicleEngineClass;

const hkClass &hknpVehicleEngine::staticClass() {
    return hknpVehicleEngineClass;
}
