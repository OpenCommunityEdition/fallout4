#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpballgun.h"

extern hkClass hknpBallGunClass;

const hkClass &hknpBallGun::staticClass() {
    return hknpBallGunClass;
}
