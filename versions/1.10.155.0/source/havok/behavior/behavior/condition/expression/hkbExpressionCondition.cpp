#include "havok/behavior/behavior/condition/expression/hkbexpressioncondition.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"

hkbExpressionCondition::hkbExpressionCondition() {
    m_compiledExpressionSet = 0;
}

hkbExpressionCondition::~hkbExpressionCondition() {}

hkbCompiledExpressionSet *hkbExpressionCondition::getCompiledExpressionSet() {
    return m_compiledExpressionSet;
}
