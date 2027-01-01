#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpspheremotion.h"

void hkpSphereMotion::getInertiaWorld(hkMatrix3f &arMatrix3f) const {
    getInertiaLocal(arMatrix3f);
}
