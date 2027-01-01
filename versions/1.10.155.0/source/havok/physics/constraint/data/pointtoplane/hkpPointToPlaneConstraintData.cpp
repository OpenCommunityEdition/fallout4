#include "havok/physics/constraint/data/pointtoplane/hkppointtoplaneconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpPointToPlaneConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 160, arConstraintInfo);
}

int hkpPointToPlaneConstraintData::getType() const {
    return 14;
}
