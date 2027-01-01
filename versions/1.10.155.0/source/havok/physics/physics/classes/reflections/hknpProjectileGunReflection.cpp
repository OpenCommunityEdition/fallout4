#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpprojectilegun.h"

extern hkClass hknpProjectileGunClass;

const hkClass &hknpProjectileGun::staticClass() {
    return hknpProjectileGunClass;
}
