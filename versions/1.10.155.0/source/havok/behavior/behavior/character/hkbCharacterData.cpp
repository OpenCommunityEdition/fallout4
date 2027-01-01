#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriverinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkbCharacterData::hkbCharacterData() : m_modelUpMS(0.0f, 1.0f, 0.0f, 0.0f), m_modelForwardMS(0.0f, 0.0f, 1.0f, 0.0f),
    m_modelRightMS(1.0f, 0.0f, 0.0f, 0.0f), m_scale(1.0f), m_numHands(2), m_numFloatSlots(0) {
}

hkbCharacterData::~hkbCharacterData() {
}

void hkbCharacterData::setStringData(hkbCharacterStringData *apHkbCharacterStringData) {
    m_stringData = apHkbCharacterStringData;
}

void hkbCharacterData::setMirroredSkeletonInfo(hkbMirroredSkeletonInfo *apHkbMirroredSkeletonInfo) {
    m_mirroredSkeletonInfo = apHkbMirroredSkeletonInfo;
}

int hkbCharacterData::getNumBoneAttachments() const {
    hkbCharacterStringData *inner = m_stringData.val();
    if (inner) {
        int iValue = m_boneAttachmentBoneIndices.getSize();
        if (inner->m_boneAttachmentNames.getSize() < iValue)
            iValue = inner->m_boneAttachmentNames.getSize();
        return iValue;
    }
    return 0;
}
