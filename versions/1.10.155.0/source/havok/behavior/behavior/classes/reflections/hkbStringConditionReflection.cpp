#include "havok/behavior/behavior/condition/string/hkbstringcondition.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbStringConditionClass;

const hkClass &hkbStringCondition::staticClass() {
    return hkbStringConditionClass;
}
