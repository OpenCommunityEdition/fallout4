#include "havok/behavior/behavior/modifier/movecharacter/hkbmovecharactermodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbMoveCharacterModifierClass;

const hkClass &hkbMoveCharacterModifier::staticClass() {
    return hkbMoveCharacterModifierClass;
}
