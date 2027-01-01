#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"

extern hkClass hknpConstraintCinfoClass;

const hkClass &hknpConstraintCinfo::staticClass() {
    return hknpConstraintCinfoClass;
}
