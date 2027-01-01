#include "havok/behavior/behavior/modifier/attribute/hkbattributemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbAttributeModifierClass;
extern hkClass hkbAttributeModifierAssignmentClass;

const hkClass &hkbAttributeModifier::Assignment::staticClass() {
    return hkbAttributeModifierAssignmentClass;
}

const hkClass &hkbAttributeModifier::staticClass() {
    return hkbAttributeModifierClass;
}
