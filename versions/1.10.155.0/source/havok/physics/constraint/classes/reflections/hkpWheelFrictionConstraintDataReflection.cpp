#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/wheelfriction/hkpwheelfrictionconstraintdata.h"

extern hkClass hkpWheelFrictionConstraintDataRuntimeClass;
extern hkClass hkpWheelFrictionConstraintDataAtomsClass;
extern hkClass hkpWheelFrictionConstraintDataClass;

const hkClass &hkpWheelFrictionConstraintData::Runtime::staticClass() {
    return hkpWheelFrictionConstraintDataRuntimeClass;
}

const hkClass &hkpWheelFrictionConstraintData::Atoms::staticClass() {
    return hkpWheelFrictionConstraintDataAtomsClass;
}

const hkClass &hkpWheelFrictionConstraintData::staticClass() {
    return hkpWheelFrictionConstraintDataClass;
}
