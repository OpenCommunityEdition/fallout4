#include "havok/behavior/utilities/modifier/alignbone/hkbalignbonemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbAlignBoneModifierClass;

const hkClass &hkbAlignBoneModifier::staticClass() {
    return hkbAlignBoneModifierClass;
}
