#include "havok/behavior/behavior/modifier/sensehandle/hkbsensehandlemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbSenseHandleModifierClass;
extern hkClass hkbSenseHandleModifierRangeClass;

const hkClass &hkbSenseHandleModifier::Range::staticClass() {
    return hkbSenseHandleModifierRangeClass;
}

const hkClass &hkbSenseHandleModifier::staticClass() {
    return hkbSenseHandleModifierClass;
}
