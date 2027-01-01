#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"

extern hkClass hkbCharacterDataClass;

const hkClass &hkbCharacterData::staticClass() {
    return hkbCharacterDataClass;
}
