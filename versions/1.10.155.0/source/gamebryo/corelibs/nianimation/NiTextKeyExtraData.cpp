#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiTextKeyExtraData.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *NiTextKeyExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiTextKeyExtraData *pTextKeyExtraData = new NiTextKeyExtraData;
    CopyMembers(pTextKeyExtraData, kCloning);
    return pTextKeyExtraData;
}

void NiTextKeyExtraData::CopyMembers(NiTextKeyExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_uiNumKeys = m_uiNumKeys;
    bool bResult = m_uiNumKeys > 0 && IsExactKindOf(&ms_RTTI);
    if (bResult) {
        pDest->m_pKeys = new NiTextKey[m_uiNumKeys];
        for (unsigned int uiI = 0; uiI < m_uiNumKeys; ++uiI) {
            pDest->m_pKeys[uiI].SetTime(m_pKeys[uiI].GetTime());
            pDest->m_pKeys[uiI].SetText(m_pKeys[uiI].GetText());
        }
    } else {
        pDest->m_pKeys = 0;
    }
}

namespace CreateNS_NiTextKeyExtraData {

NiObject *Create() {
    return NiTextKeyExtraData::CreateObject();
}

}  // namespace CreateNS_NiTextKeyExtraData

NiObject *NiTextKeyExtraData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 53);
    return new NiTextKeyExtraData;
}

void NiTextKeyExtraData::LoadBinary(NiStream &stream) {
    NiExtraData::LoadBinary(stream);
    unsigned int uiCount;
    NiStreamLoadBinary(stream, uiCount);
    if (uiCount) {
        NiTextKey *pTextKeys = new NiTextKey[uiCount];
        for (unsigned int uiI = 0; uiI < uiCount; ++uiI)
            pTextKeys[uiI].LoadBinary(stream);
        m_pKeys = pTextKeys;
        m_uiNumKeys = uiCount;
    }
}

void NiTextKeyExtraData::LinkObject(NiStream &stream) {
    NiExtraData::LinkObject(stream);
}

bool NiTextKeyExtraData::RegisterStreamables(NiStream &stream) {
    if (!NiExtraData::RegisterStreamables(stream))
        return false;
    for (unsigned int uiI = 0; uiI < m_uiNumKeys; ++uiI)
        m_pKeys[uiI].RegisterStreamables(stream);
    return true;
}

void NiTextKeyExtraData::SaveBinary(NiStream &stream) {
    NiExtraData::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_uiNumKeys);
    for (unsigned int i = 0; i < m_uiNumKeys; ++i)
        m_pKeys[i].SaveBinary(stream);
}

bool NiTextKeyExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (!NiObject::IsEqual(pObject))
        return false;
    if (m_uiNumKeys != static_cast<NiTextKeyExtraData *>(pObject)->m_uiNumKeys)
        return false;
    for (unsigned int uiI = 0; uiI < m_uiNumKeys; ++uiI) {
        if (m_pKeys[uiI].GetTime() != static_cast<NiTextKeyExtraData *>(pObject)->m_pKeys[uiI].GetTime()
            || operator!=(m_pKeys[uiI].GetText(), static_cast<NiTextKeyExtraData *>(pObject)->m_pKeys[uiI].GetText()))
            return false;
    }
    return true;
}
