#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpDeformableFixedConstraintData::setInBodySpace(const hkTransformf &first, const hkTransformf &second) {
    m_atoms.m_transforms.m_transformA = first;
    m_atoms.m_transforms.m_transformB = second;
}

void hkpDeformableFixedConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_transforms, 336, arConstraintInfo);
}

hkBool hkpDeformableFixedConstraintData::isValid() const {
    return hkBool(true);
}

int hkpDeformableFixedConstraintData::getType() const {
    return 24;
}
