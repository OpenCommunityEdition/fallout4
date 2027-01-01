#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"

extern hkClass hkbRagdollInterfaceClass;

const hkClass &hkbRagdollInterface::staticClass() {
    return hkbRagdollInterfaceClass;
}
