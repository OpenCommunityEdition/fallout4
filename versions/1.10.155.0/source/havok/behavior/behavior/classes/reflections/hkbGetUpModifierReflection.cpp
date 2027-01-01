#include "havok/behavior/behavior/modifier/getup/hkbgetupmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbGetUpModifierClass;

const hkClass &hkbGetUpModifier::staticClass() {
    return hkbGetUpModifierClass;
}
