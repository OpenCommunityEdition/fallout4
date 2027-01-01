#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/niuvdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiUVData.cpp"

NiUVData::NiUVData() : m_uiNumUOffsetKeys(0), m_pkUOffsetKeys(0), m_eUOffsetType(NiAnimationKey::NOINTERP), m_uiNumVOffsetKeys(0),
                   m_pkVOffsetKeys(0), m_eVOffsetType(NiAnimationKey::NOINTERP), m_uiNumUTilingKeys(0), m_pkUTilingKeys(0),
                   m_eUTilingType(NiAnimationKey::NOINTERP), m_uiNumVTilingKeys(0), m_pkVTilingKeys(0),
                   m_eVTilingType(NiAnimationKey::NOINTERP), m_fLastUOffset(0.0f), m_fLastVOffset(0.0f), m_fLastUTiling(1.0f),
                   m_fLastVTiling(1.0f), m_ucUOffsetSize(0), m_ucVOffsetSize(0), m_ucUTilingSize(0), m_ucVTilingSize(0) {}

void NiUVData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    NiAnimationKey *pkKeys;
    if (m_uiNumUOffsetKeys) {
        NiFloatKey *pFloatKey = m_pkUOffsetKeys;
        NiAnimationKey::KeyType eValue = m_eUOffsetType;
        pkKeys = pFloatKey;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, eValue, pkKeys, m_uiNumUOffsetKeys, fStartTime, fEndTime);
        m_pkUOffsetKeys = static_cast<NiFloatKey *>(pkKeys);
    }
    if (m_uiNumVOffsetKeys) {
        NiFloatKey *pOtherFloatKey = m_pkVOffsetKeys;
        NiAnimationKey::KeyType eOtherValue = m_eVOffsetType;
        pkKeys = pOtherFloatKey;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, eOtherValue, pkKeys, m_uiNumVOffsetKeys, fStartTime, fEndTime);
        m_pkVOffsetKeys = static_cast<NiFloatKey *>(pkKeys);
    }
    if (m_uiNumUTilingKeys) {
        NiFloatKey *pNewFloatKey = m_pkUTilingKeys;
        NiAnimationKey::KeyType eNewValue = m_eUTilingType;
        pkKeys = pNewFloatKey;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, eNewValue, pkKeys, m_uiNumUTilingKeys, fStartTime, fEndTime);
        m_pkUTilingKeys = static_cast<NiFloatKey *>(pkKeys);
    }
    if (m_uiNumVTilingKeys) {
        NiFloatKey *pNextFloatKey = m_pkVTilingKeys;
        NiAnimationKey::KeyType eNextValue = m_eVTilingType;
        pkKeys = pNextFloatKey;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY, eNextValue, pkKeys, m_uiNumVTilingKeys, fStartTime, fEndTime);
        m_pkVTilingKeys = static_cast<NiFloatKey *>(pkKeys);
    }
}

namespace CreateNS_NiUVData {

NiObject *Create() {
    return NiUVData::CreateObject();
}

}  // namespace CreateNS_NiUVData

NiObject *NiUVData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 260);
    return new NiUVData;
}

void NiUVData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiUVData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void NiUVData::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiNumUOffsetKeys);
    if (m_uiNumUOffsetKeys > 0) {
        NiStreamSaveEnum(kStream, m_eUOffsetType);
        void (*save)(NiStream &, NiAnimationKey *, unsigned int) = NiFloatKey::GetSaveFunction(m_eUOffsetType);
        save(kStream, m_pkUOffsetKeys, m_uiNumUOffsetKeys);
    }
    NiStreamSaveBinary(kStream, m_uiNumVOffsetKeys);
    if (m_uiNumVOffsetKeys > 0) {
        NiStreamSaveEnum(kStream, m_eVOffsetType);
        void (*pData)(NiStream &, NiAnimationKey *, unsigned int) = NiFloatKey::GetSaveFunction(m_eVOffsetType);
        pData(kStream, m_pkVOffsetKeys, m_uiNumVOffsetKeys);
    }
    NiStreamSaveBinary(kStream, m_uiNumUTilingKeys);
    if (m_uiNumUTilingKeys > 0) {
        NiStreamSaveEnum(kStream, m_eUTilingType);
        void (*otherSave)(NiStream &, NiAnimationKey *, unsigned int) = NiFloatKey::GetSaveFunction(m_eUTilingType);
        otherSave(kStream, m_pkUTilingKeys, m_uiNumUTilingKeys);
    }
    NiStreamSaveBinary(kStream, m_uiNumVTilingKeys);
    if (m_uiNumVTilingKeys > 0) {
        NiStreamSaveEnum(kStream, m_eVTilingType);
        void (*newSave)(NiStream &, NiAnimationKey *, unsigned int) = NiFloatKey::GetSaveFunction(m_eVTilingType);
        newSave(kStream, m_pkVTilingKeys, m_uiNumVTilingKeys);
    }
}
