#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/hinge/hkphingeconstraintdata.h"

extern hkClass hkpHingeConstraintDataAtomsClass;
extern hkClass hkpHingeConstraintDataClass;

const hkClass &hkpHingeConstraintData::Atoms::staticClass() {
    return hkpHingeConstraintDataAtomsClass;
}

const hkClass &hkpHingeConstraintData::staticClass() {
    return hkpHingeConstraintDataClass;
}
