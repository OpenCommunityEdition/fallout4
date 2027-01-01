#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBoolInterpolator::NiBoolInterpolator(NiBoolData *pkBoolData) : m_bBoolValue(NiInterpolator::INVALID_BOOL), m_spBoolData(pkBoolData),
                                       m_uiLastIdx(0) {}

NiBoolInterpolator::NiBoolInterpolator(bool bPoseValue) : m_bBoolValue(bPoseValue) {
    m_spBoolData = 0;
    m_uiLastIdx = 0;
}

bool NiBoolInterpolator::IsBoolValueSupported() const {
    return true;
}

unsigned short NiBoolInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiBoolInterpolator::GetKeyCount(unsigned short usChannel) const {
    NiBoolData *data = m_spBoolData;
    if (!data)
        return 0;
    return data->GetNumKeys();
}

NiAnimationKey::KeyContent NiBoolInterpolator::GetKeyContent(unsigned short usChannel) const {
    return NiAnimationKey::BOOLKEY;
}

bool NiBoolInterpolator::GetChannelPosed(unsigned short usChannel) const {
    if (m_spBoolData)
        return false;
    if (m_bBoolValue == INVALID_BOOL)
        return false;
    return true;
}

void NiBoolInterpolator::Collapse() {
    if (m_spBoolData) {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiBoolKey *pkKeys = m_spBoolData->GetAnim(uiNumKeys, eType, ucSize);
        if (!uiNumKeys) {
            m_spBoolData = 0;
            m_bBoolValue = INVALID_BOOL;
        } else {
            bool bValue = pkKeys->GetKeyAt(0, ucSize)->GetBool();
            bool bCollapse = false;
            if (uiNumKeys == 1) {
                bCollapse = true;
            } else if (eType == NiAnimationKey::LINKEY || eType == NiAnimationKey::STEPKEY) {
                bCollapse = true;
                for (unsigned int ui = 1; bCollapse && ui < uiNumKeys; ++ui) {
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetBool() != bValue)
                        bCollapse = false;
                }
            }
            if (bCollapse) {
                m_spBoolData = 0;
                m_bBoolValue = bValue;
            }
        }
    }
}

void NiBoolInterpolator::SetPoseValue(bool bPoseValue) {
    m_spBoolData = 0;
    m_bBoolValue = bPoseValue;
}

void NiBoolInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    NiBoolData *data = m_spBoolData;
    if (data)
        data->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

NiInterpolator *NiBoolInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) {
    NiInterpolator *interp = NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime);
    if (m_spBoolData && interp) {
        NiPointer<NiBoolData> spnewBoolData;
        m_spBoolData->GetSequenceData(aStartTime, aEndTime, spnewBoolData);
        static_cast<NiBoolInterpolator *>(interp)->SetBoolData(spnewBoolData);
        static_cast<NiBoolInterpolator *>(interp)->m_uiLastIdx = 0;
    }
    return interp;
}

void NiBoolInterpolator::CopyMembers(NiBoolInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_bBoolValue = m_bBoolValue;
    pkDest->m_spBoolData = m_spBoolData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

namespace CreateNS_NiBoolInterpolator {

NiObject *Create() {
    return NiBoolInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBoolInterpolator

void NiBoolInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_bBoolValue);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spBoolData = static_cast<NiBoolData *>(pResolveLinkID);
}

void NiBoolInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiBoolInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    NiBoolData *obj = m_spBoolData;
    if (obj)
        obj->RegisterStreamables(kStream);
    return true;
}

void NiBoolInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_bBoolValue);
    kStream.SaveLinkID(m_spBoolData);
}

bool NiBoolInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
        return false;
    if (m_bBoolValue != static_cast<NiBoolInterpolator *>(pkObject)->m_bBoolValue)
        return false;
    if ((m_spBoolData && !static_cast<NiBoolInterpolator *>(pkObject)->m_spBoolData) || (!m_spBoolData
        && static_cast<NiBoolInterpolator *>(pkObject)->m_spBoolData))
        return false;
    if (m_spBoolData && !m_spBoolData->IsEqual(static_cast<NiBoolInterpolator *>(pkObject)->m_spBoolData))
        return false;
    return true;
}
