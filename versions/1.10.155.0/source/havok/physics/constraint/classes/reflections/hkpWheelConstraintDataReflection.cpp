#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/wheel/hkpwheelconstraintdata.h"

extern hkClass hkpWheelConstraintDataAtomsClass;
extern hkClass hkpWheelConstraintDataClass;

const hkClass &hkpWheelConstraintData::Atoms::staticClass() {
    return hkpWheelConstraintDataAtomsClass;
}

const hkClass &hkpWheelConstraintData::staticClass() {
    return hkpWheelConstraintDataClass;
}
