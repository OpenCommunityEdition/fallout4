#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"

extern hkClass hkbJigglerModifierClass;

const hkClass &hkbJigglerModifier::staticClass() {
    return hkbJigglerModifierClass;
}
