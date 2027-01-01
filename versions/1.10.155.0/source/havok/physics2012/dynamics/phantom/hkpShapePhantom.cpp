#include "havok/physics2012/dynamics/phantom/hkpphantom.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"
#include "havok/source/physics2012/dynamics/phantom/hkpshapephantom.h"

hkMotionState *hkpShapePhantom::getMotionState() {
    return &m_motionState;
}

void hkpShapePhantom::deallocateInternalArrays() {
    hkpPhantom::deallocateInternalArrays();
}
