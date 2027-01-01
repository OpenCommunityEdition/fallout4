#include "havok/source/behavior/utilities/visualdebugger/hkbcharacterdebugdata.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbCharacterDebugData::getSkinIds(hkbCharacterSkinInfo &arHkbCharacterSkinInfo) {
    for (int i = 0; i < m_skins.getSize(); ++i)
        arHkbCharacterSkinInfo.m_deformableSkins.pushBack(m_skins[i].m_id);
    for (int j = 0; j < m_boneAttachments.getSize(); ++j)
        arHkbCharacterSkinInfo.m_rigidSkins.pushBack(m_boneAttachments[j].m_id);
}
