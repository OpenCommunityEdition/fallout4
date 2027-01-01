#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/rotational/hkprotationalconstraintdata.h"

extern hkClass hkpRotationalConstraintDataAtomsClass;
extern hkClass hkpRotationalConstraintDataClass;

const hkClass &hkpRotationalConstraintData::Atoms::staticClass() {
    return hkpRotationalConstraintDataAtomsClass;
}

const hkClass &hkpRotationalConstraintData::staticClass() {
    return hkpRotationalConstraintDataClass;
}
