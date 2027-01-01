#include "havok/behavior/behavior/condition/script/hkbscriptcondition.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbScriptConditionClass;

const hkClass &hkbScriptCondition::staticClass() {
    return hkbScriptConditionClass;
}
