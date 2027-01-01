#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"

extern hkClass hkbExpressionDataClass;
extern hkClass hkbExpressionDataArrayClass;
extern hkClass hkbEvaluateExpressionModifierClass;
extern hkClass hkbEvaluateExpressionModifierInternalExpressionDataClass;

const hkClass &hkbEvaluateExpressionModifier::InternalExpressionData::staticClass() {
    return hkbEvaluateExpressionModifierInternalExpressionDataClass;
}

const hkClass &hkbEvaluateExpressionModifier::staticClass() {
    return hkbEvaluateExpressionModifierClass;
}

const hkClass &hkbExpressionData::staticClass() {
    return hkbExpressionDataClass;
}

const hkClass &hkbExpressionDataArray::staticClass() {
    return hkbExpressionDataArrayClass;
}
