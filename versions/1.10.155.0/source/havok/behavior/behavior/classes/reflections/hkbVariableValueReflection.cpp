#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"

extern hkClass hkbVariableValueClass;
extern hkClass hkbVariableBoundsClass;

const hkClass &hkbVariableBounds::staticClass() {
    return hkbVariableBoundsClass;
}

const hkClass &hkbVariableValue::staticClass() {
    return hkbVariableValueClass;
}
