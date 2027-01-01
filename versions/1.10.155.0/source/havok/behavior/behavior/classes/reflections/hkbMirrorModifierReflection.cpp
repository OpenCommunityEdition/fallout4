#include "havok/behavior/behavior/modifier/mirror/hkbmirrormodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbMirrorModifierClass;

const hkClass &hkbMirrorModifier::staticClass() {
    return hkbMirrorModifierClass;
}
