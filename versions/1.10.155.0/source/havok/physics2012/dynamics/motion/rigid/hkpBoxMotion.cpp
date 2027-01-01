#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpboxmotion.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

void hkpBoxMotion::getInertiaWorld(hkMatrix3f &arMatrix3f) const {
    getInertiaLocal(arMatrix3f);
    arMatrix3f.changeBasis(m_motionState.getTransform().getRotation());
}
