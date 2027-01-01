#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"

extern hkClass BSDirectAtModifierClass;

const hkClass &BSDirectAtModifier::staticClass() {
    return BSDirectAtModifierClass;
}
