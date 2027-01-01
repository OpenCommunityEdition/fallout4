#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/collide/filter/constraint/hknpconstraintcollisionfilter.h"

extern hkClass hknpConstraintCollisionFilterClass;

const hkClass &hknpConstraintCollisionFilter::staticClass() {
    return hknpConstraintCollisionFilterClass;
}
