#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/physicsbridge/ragdoll/hkbnpragdollinterface.h"

extern hkClass hkbnpRagdollInterfaceClass;

const hkClass &hkbnpRagdollInterface::staticClass() {
    return hkbnpRagdollInterfaceClass;
}
