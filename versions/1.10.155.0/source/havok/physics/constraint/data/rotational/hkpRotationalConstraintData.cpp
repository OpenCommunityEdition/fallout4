#include "havok/common/base/math/quaternion/hkquaternionf.h"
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

int hkpRotationalConstraintData::getType() const {
    return 16;
}
