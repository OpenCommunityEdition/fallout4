#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"

extern hkClass hknpFirstPersonGunClass;

const hkClass &hknpFirstPersonGun::staticClass() {
    return hknpFirstPersonGunClass;
}
