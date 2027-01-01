#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpDeformableFixedConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 336, arConstraintInfo);
}

hkBool hkpDeformableFixedConstraintData::isValid() const {
    return hkBool(true);
}

int hkpDeformableFixedConstraintData::getType() const {
    return 24;
}
