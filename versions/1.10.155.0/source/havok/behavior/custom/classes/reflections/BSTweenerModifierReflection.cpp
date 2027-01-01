#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bstweener/bstweenermodifier.h"

extern hkClass BSTweenerModifierClass;

const hkClass &BSTweenerModifier::staticClass() {
    return BSTweenerModifierClass;
}
