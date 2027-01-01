#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

extern hkClass hknpPhysicsSystemDataClass;

const hkClass &hknpPhysicsSystemData::staticClass() {
    return hknpPhysicsSystemDataClass;
}
