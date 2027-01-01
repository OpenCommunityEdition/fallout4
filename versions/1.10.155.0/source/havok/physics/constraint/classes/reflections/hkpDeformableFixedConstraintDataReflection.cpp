#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.h"

extern hkClass hkpDeformableFixedConstraintDataAtomsClass;
extern hkClass hkpDeformableFixedConstraintDataClass;

const hkClass &hkpDeformableFixedConstraintData::Atoms::staticClass() {
    return hkpDeformableFixedConstraintDataAtomsClass;
}

const hkClass &hkpDeformableFixedConstraintData::staticClass() {
    return hkpDeformableFixedConstraintDataClass;
}
