#include "havok/behavior/behavior/condition/expression/hkbexpressioncondition.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbExpressionConditionClass;

const hkClass &hkbExpressionCondition::staticClass() {
    return hkbExpressionConditionClass;
}
