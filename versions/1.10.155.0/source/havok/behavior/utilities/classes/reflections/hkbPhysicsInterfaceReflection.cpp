#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

extern hkClass hkbPhysicsInterfaceClass;

const hkClass &hkbPhysicsInterface::staticClass() {
    return hkbPhysicsInterfaceClass;
}
