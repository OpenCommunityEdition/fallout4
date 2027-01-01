#include "havok/behavior/utilities/physics/nullphysicsinterface/hkbnullphysicsinterface.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbNullPhysicsInterfaceClass;

const hkClass &hkbNullPhysicsInterface::staticClass() {
    return hkbNullPhysicsInterfaceClass;
}
