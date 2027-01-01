#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsalignbonemodifier.h"

extern hkClass BSAlignBoneModifierClass;

const hkClass &BSAlignBoneModifier::staticClass() {
    return BSAlignBoneModifierClass;
}
