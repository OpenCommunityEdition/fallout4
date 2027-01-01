#include "havok/behavior/behavior/condition/expression/hkbexpressioncondition.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"

hkbCompiledExpressionSet *hkbExpressionCondition::getCompiledExpressionSet() {
    return m_compiledExpressionSet;
}
