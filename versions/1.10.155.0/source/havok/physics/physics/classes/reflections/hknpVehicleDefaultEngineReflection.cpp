#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/vehicle/engine/default/hknpvehicledefaultengine.h"

extern hkClass hknpVehicleDefaultEngineClass;

const hkClass &hknpVehicleDefaultEngine::staticClass() {
    return hknpVehicleDefaultEngineClass;
}
