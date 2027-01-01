#include "havok/physics/constraint/data/pulley/hkppulleyconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

void hkpPulleyConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo &arConstraintInfo) const {
    hkpConstraintData::getConstraintInfoUtil(&m_atoms.m_translations, 112, arConstraintInfo);
}

int hkpPulleyConstraintData::getType() const {
    return 15;
}
