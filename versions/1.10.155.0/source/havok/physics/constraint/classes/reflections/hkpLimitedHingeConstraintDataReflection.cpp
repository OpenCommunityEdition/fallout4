#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"

extern hkClass hkpLimitedHingeConstraintDataAtomsClass;
extern hkClass hkpLimitedHingeConstraintDataClass;

const hkClass &hkpLimitedHingeConstraintData::Atoms::staticClass() {
    return hkpLimitedHingeConstraintDataAtomsClass;
}

const hkClass &hkpLimitedHingeConstraintData::staticClass() {
    return hkpLimitedHingeConstraintDataClass;
}
