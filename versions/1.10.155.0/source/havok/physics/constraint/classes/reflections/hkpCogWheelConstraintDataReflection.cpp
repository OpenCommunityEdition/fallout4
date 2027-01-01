#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h"

extern hkClass hkpCogWheelConstraintDataAtomsClass;
extern hkClass hkpCogWheelConstraintDataClass;

const hkClass &hkpCogWheelConstraintData::Atoms::staticClass() {
    return hkpCogWheelConstraintDataAtomsClass;
}

const hkClass &hkpCogWheelConstraintData::staticClass() {
    return hkpCogWheelConstraintDataClass;
}
