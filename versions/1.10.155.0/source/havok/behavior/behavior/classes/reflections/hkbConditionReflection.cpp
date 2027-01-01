#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"

extern hkClass hkbConditionClass;

const hkClass &hkbCondition::staticClass() {
    return hkbConditionClass;
}
