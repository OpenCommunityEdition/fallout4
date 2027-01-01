#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"

extern hkClass hkpWrappedConstraintDataClass;

const hkClass &hkpWrappedConstraintData::staticClass() {
    return hkpWrappedConstraintDataClass;
}
