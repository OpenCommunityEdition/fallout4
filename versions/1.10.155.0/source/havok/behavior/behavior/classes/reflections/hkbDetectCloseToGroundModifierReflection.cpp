#include "havok/behavior/behavior/modifier/detectclosetoground/hkbdetectclosetogroundmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbDetectCloseToGroundModifierClass;

const hkClass &hkbDetectCloseToGroundModifier::staticClass() {
    return hkbDetectCloseToGroundModifierClass;
}
