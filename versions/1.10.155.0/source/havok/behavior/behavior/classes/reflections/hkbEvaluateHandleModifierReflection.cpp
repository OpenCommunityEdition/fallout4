#include "havok/behavior/behavior/modifier/evaluatehandle/hkbevaluatehandlemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbEvaluateHandleModifierClass;

const hkClass &hkbEvaluateHandleModifier::staticClass() {
    return hkbEvaluateHandleModifierClass;
}
