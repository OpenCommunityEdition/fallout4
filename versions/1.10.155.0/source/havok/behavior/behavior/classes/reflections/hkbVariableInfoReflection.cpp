#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"

extern hkClass hkbVariableInfoClass;

const hkClass &hkbVariableInfo::staticClass() {
    return hkbVariableInfoClass;
}
