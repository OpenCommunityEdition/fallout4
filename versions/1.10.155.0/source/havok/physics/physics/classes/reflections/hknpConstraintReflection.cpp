#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"

extern hkClass hknpConstraintClass;

const hkClass &hknpConstraint::staticClass() {
    return hknpConstraintClass;
}
