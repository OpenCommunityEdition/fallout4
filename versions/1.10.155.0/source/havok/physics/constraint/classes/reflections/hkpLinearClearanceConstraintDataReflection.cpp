#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/clearance/hkplinearclearanceconstraintdata.h"

extern hkClass hkpLinearClearanceConstraintDataAtomsClass;
extern hkClass hkpLinearClearanceConstraintDataClass;

const hkClass &hkpLinearClearanceConstraintData::Atoms::staticClass() {
    return hkpLinearClearanceConstraintDataAtomsClass;
}

const hkClass &hkpLinearClearanceConstraintData::staticClass() {
    return hkpLinearClearanceConstraintDataClass;
}
