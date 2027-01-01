#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/dynamics/constraint/breakable/hknpbreakableconstraintdata.h"

extern hkClass hknpBreakableConstraintDataClass;

const hkClass &hknpBreakableConstraintData::staticClass() {
    return hknpBreakableConstraintDataClass;
}
