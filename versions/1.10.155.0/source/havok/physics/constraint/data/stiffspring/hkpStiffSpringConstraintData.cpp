#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/stiffspring/hkpstiffspringconstraintdata.h"

void hkpStiffSpringConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_pivots, 76, arConstraintInfo);
}

int hkpStiffSpringConstraintData::getType() const {
    return 8;
}
