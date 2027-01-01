#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"

extern hkClass hknpCharacterRigidBodyCinfoClass;

const hkClass &hknpCharacterRigidBodyCinfo::staticClass() {
    return hknpCharacterRigidBodyCinfoClass;
}
