#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/rotational/hkprotationalconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpRotationalConstraintData::setInWorldSpace(const hkQuaternionf &arQuaternionf, const hkQuaternionf &arQuaternionf2) {
    m_atoms.m_rotations.m_rotationA.set(arQuaternionf);
    m_atoms.m_rotations.m_rotationB.set(arQuaternionf2);
}

void hkpRotationalConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_rotations, 128, arConstraintInfo);
}

void hkpRotationalConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo &infoOut) const {
    if (wantRuntime) {
        infoOut.m_numSolverResults = 3;
        infoOut.m_sizeOfExternalRuntime = 24;
    } else {
        infoOut.m_numSolverResults = 0;
        infoOut.m_sizeOfExternalRuntime = 0;
    }
}

int hkpRotationalConstraintData::getType() const {
    return 16;
}
