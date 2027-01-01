#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

extern hkClass hkMotionStateClass;

const hkClass &hkMotionState::staticClass() {
    return hkMotionStateClass;
}
