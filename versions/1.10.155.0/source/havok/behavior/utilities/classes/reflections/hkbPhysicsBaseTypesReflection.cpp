#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"

extern hkClass hkbConstraintSetupClass;
extern hkClass hkbRagdollControllerSetupClass;
extern hkClass hkbShapeSetupClass;
extern hkClass hkbRigidBodySetupClass;
extern hkClass hkbCharacterControllerSetupClass;

const hkClass &hkbCharacterControllerSetup::staticClass() {
    return hkbCharacterControllerSetupClass;
}

const hkClass &hkbConstraintSetup::staticClass() {
    return hkbConstraintSetupClass;
}

const hkClass &hkbRagdollControllerSetup::staticClass() {
    return hkbRagdollControllerSetupClass;
}

const hkClass &hkbRigidBodySetup::staticClass() {
    return hkbRigidBodySetupClass;
}

const hkClass &hkbShapeSetup::staticClass() {
    return hkbShapeSetupClass;
}
