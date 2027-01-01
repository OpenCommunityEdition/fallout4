#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"

extern hkClass hkbnpPhysicsInterfaceClass;

const hkClass &hkbnpPhysicsInterface::staticClass() {
    return hkbnpPhysicsInterfaceClass;
}
