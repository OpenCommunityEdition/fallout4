#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"

extern hkClass hkbCharacterSetupClass;

const hkClass &hkbCharacterSetup::staticClass() {
    return hkbCharacterSetupClass;
}
