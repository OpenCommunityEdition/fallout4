#include "havok/behavior/custom/modifier/bsrandomalarm/bsrandomalarmmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSRandomAlarmModifierClass;

const hkClass &BSRandomAlarmModifier::staticClass() {
    return BSRandomAlarmModifierClass;
}
