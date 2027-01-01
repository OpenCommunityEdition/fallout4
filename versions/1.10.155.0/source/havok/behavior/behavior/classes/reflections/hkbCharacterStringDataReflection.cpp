#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"

extern hkClass hkbCharacterStringDataClass;
extern hkClass hkbCharacterStringDataFileNameMeshNamePairClass;

const hkClass &hkbCharacterStringData::FileNameMeshNamePair::staticClass() {
    return hkbCharacterStringDataFileNameMeshNamePairClass;
}

const hkClass &hkbCharacterStringData::staticClass() {
    return hkbCharacterStringDataClass;
}
