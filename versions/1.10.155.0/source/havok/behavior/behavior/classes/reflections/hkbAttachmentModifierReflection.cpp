#include "havok/behavior/behavior/modifier/attachment/hkbattachmentmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbAttachmentModifierClass;

const hkClass &hkbAttachmentModifier::staticClass() {
    return hkbAttachmentModifierClass;
}
