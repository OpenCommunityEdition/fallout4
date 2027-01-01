#include "havok/behavior/behavior/condition/expression/hkbexpressioncondition.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkbExpressionCondition::hkbExpressionCondition() {
    m_compiledExpressionSet = 0;
}

hkbExpressionCondition::~hkbExpressionCondition() {}

bool hkbExpressionCondition::isTrue(const hkbContext &context) const {
    float fValue = 0.0f;
    if (m_compiledExpressionSet->evaluateExpression(context, 0, fValue))
        return fValue != 0.0f;
    return false;
}

hkbCompiledExpressionSet *hkbExpressionCondition::getCompiledExpressionSet() {
    return m_compiledExpressionSet;
}
