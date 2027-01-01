#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"

extern const hkClass hkbRagdollInterfaceClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hkbRagdollInterfaceClass(
    "hkbRagdollInterface",
    &hkReferencedObjectClass,
    sizeof(hkbRagdollInterface),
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

const hkClass &hkbRagdollInterface::staticClass() {
    return hkbRagdollInterfaceClass;
}
