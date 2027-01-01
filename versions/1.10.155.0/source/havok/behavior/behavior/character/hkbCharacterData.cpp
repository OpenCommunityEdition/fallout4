#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"

void hkbCharacterData::setStringData(hkbCharacterStringData *apHkbCharacterStringData) {
    m_stringData = apHkbCharacterStringData;
}

void hkbCharacterData::setMirroredSkeletonInfo(hkbMirroredSkeletonInfo *apHkbMirroredSkeletonInfo) {
    m_mirroredSkeletonInfo = apHkbMirroredSkeletonInfo;
}
