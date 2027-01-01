#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/modifier/eventdriven/hkbeventdrivenmodifier.h"

extern hkClass hkbEventDrivenModifierClass;

const hkClass &hkbEventDrivenModifier::staticClass() {
    return hkbEventDrivenModifierClass;
}
