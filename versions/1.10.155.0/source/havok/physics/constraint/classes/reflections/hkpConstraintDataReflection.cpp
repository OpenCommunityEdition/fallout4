#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

extern hkClass hkpConstraintDataClass;

const hkClass &hkpConstraintData::staticClass() {
    return hkpConstraintDataClass;
}
