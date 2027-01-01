#include "havok/behavior/behavior/modifier/timer/hkbtimermodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbTimerModifierClass;

const hkClass &hkbTimerModifier::staticClass() {
    return hkbTimerModifierClass;
}
