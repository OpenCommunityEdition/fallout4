#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"

extern hkClass hkbVariableValueSetClass;

const hkClass &hkbVariableValueSet::staticClass() {
    return hkbVariableValueSetClass;
}
