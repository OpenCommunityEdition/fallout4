#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bstimer/bstimermodifier.h"

extern hkClass BSTimerModifierClass;

const hkClass &BSTimerModifier::staticClass() {
    return BSTimerModifierClass;
}
