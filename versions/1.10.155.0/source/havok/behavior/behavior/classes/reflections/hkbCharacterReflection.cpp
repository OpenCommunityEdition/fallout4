#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

extern hkClass hkbCharacterClass;

const hkClass &hkbCharacter::staticClass() {
    return hkbCharacterClass;
}
