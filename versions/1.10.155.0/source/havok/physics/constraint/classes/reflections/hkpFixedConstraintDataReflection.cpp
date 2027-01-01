#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/fixed/hkpfixedconstraintdata.h"

extern hkClass hkpFixedConstraintDataAtomsClass;
extern hkClass hkpFixedConstraintDataClass;

const hkClass &hkpFixedConstraintData::Atoms::staticClass() {
    return hkpFixedConstraintDataAtomsClass;
}

const hkClass &hkpFixedConstraintData::staticClass() {
    return hkpFixedConstraintDataClass;
}
