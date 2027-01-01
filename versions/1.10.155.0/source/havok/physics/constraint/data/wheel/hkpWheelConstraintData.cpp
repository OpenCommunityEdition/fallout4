#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/wheel/hkpwheelconstraintdata.h"

void hkpWheelConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_suspensionBase, 336, arConstraintInfo);
}

int hkpWheelConstraintData::getType() const {
    return 9;
}
