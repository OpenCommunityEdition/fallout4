#include "havok/behavior/behavior/modifier/transformvector/hkbtransformvectormodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbTransformVectorModifierClass;

const hkClass &hkbTransformVectorModifier::staticClass() {
    return hkbTransformVectorModifierClass;
}
