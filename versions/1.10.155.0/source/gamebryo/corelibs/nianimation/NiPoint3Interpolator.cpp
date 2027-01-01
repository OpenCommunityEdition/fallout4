#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiPoint3Interpolator::NiPoint3Interpolator(NiPoint3 kPoseValue) : m_kPoint3Value(kPoseValue) {
    m_spPoint3Data = 0;
    m_uiLastIdx = 0;
}

bool NiPoint3Interpolator::IsPoint3ValueSupported() const {
    return true;
}

unsigned short NiPoint3Interpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiPoint3Interpolator::GetKeyCount(unsigned short usChannel) const {
    NiPosData *pPosData = m_spPoint3Data;
    if (!pPosData)
        return 0;
    return pPosData->GetNumKeys();
}

NiAnimationKey::KeyContent NiPoint3Interpolator::GetKeyContent(unsigned short usChannel) const {
    return NiAnimationKey::POSKEY;
}

bool NiPoint3Interpolator::GetChannelPosed(unsigned short usChannel) const {
    if (m_spPoint3Data)
        return false;
    if (INVALID_POINT3.x != m_kPoint3Value.x || INVALID_POINT3.y != m_kPoint3Value.y || INVALID_POINT3.z != m_kPoint3Value.z)
        return true;
    return false;
}

void NiPoint3Interpolator::Collapse() {
    if (m_spPoint3Data) {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey *pkKeys = m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
        if (!uiNumKeys) {
            m_spPoint3Data = 0;
            m_kPoint3Value = INVALID_POINT3;
        } else {
            NiPoint3 kValue = pkKeys->GetKeyAt(0, ucSize)->GetPos();
            bool bCollapse = false;
            if (uiNumKeys == 1) {
                bCollapse = true;
            } else if (eType == NiAnimationKey::LINKEY || eType == NiAnimationKey::STEPKEY) {
                bCollapse = true;
                for (unsigned int ui = 1; bCollapse && ui < uiNumKeys; ++ui) {
                    NiPosKey *pkKey = pkKeys->GetKeyAt(ui, ucSize);
                    if (pkKey->GetPos() != kValue)
                        bCollapse = false;
                }
            }
            if (bCollapse) {
                m_spPoint3Data = 0;
                m_kPoint3Value = kValue;
            }
        }
    }
}

void NiPoint3Interpolator::SetPoseValue(NiPoint3 kPoseValue) {
    m_spPoint3Data = 0;
    m_kPoint3Value = kPoseValue;
}

void NiPoint3Interpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spPoint3Data)
        m_spPoint3Data->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

NiInterpolator *NiPoint3Interpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) {
    NiInterpolator *sequenceInterpolator = NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime);
    if (m_spPoint3Data && sequenceInterpolator) {
        NiPointer<NiPosData> spnewPoint3Data;
        m_spPoint3Data->GetSequenceData(aStartTime, aEndTime, spnewPoint3Data);
        static_cast<NiPoint3Interpolator *>(sequenceInterpolator)->SetPoint3Data(spnewPoint3Data);
        static_cast<NiPoint3Interpolator *>(sequenceInterpolator)->m_uiLastIdx = 0;
    }
    return sequenceInterpolator;
}

bool NiPoint3Interpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) {
    if (!TimeHasChanged(fTime)) {
        kValue = m_kPoint3Value;
        if (m_kPoint3Value == INVALID_POINT3)
            return false;
        return true;
    }
    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiPosKey *pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
        m_kPoint3Value = NiPosKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);
    if (m_kPoint3Value == INVALID_POINT3)
        return false;
    kValue = m_kPoint3Value;
    m_fLastTime = fTime;
    return true;
}

void NiPoint3Interpolator::CopyMembers(NiPoint3Interpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kPoint3Value = m_kPoint3Value;
    pkDest->m_spPoint3Data = m_spPoint3Data;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

namespace CreateNS_NiPoint3Interpolator {

NiObject *Create() {
    return NiPoint3Interpolator::CreateObject();
}

}  // namespace CreateNS_NiPoint3Interpolator

void NiPoint3Interpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    m_kPoint3Value.LoadBinary(kStream);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spPoint3Data = static_cast<NiPosData *>(pResolveLinkID);
}

void NiPoint3Interpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiPoint3Interpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spPoint3Data)
        m_spPoint3Data->RegisterStreamables(kStream);
    return true;
}

void NiPoint3Interpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    m_kPoint3Value.SaveBinary(kStream);
    kStream.SaveLinkID(m_spPoint3Data);
}

bool NiPoint3Interpolator::IsEqual(NiObject *pkObject) {
    if (!NiKeyBasedInterpolator::IsEqual(pkObject)
        || m_kPoint3Value.x != static_cast<NiPoint3Interpolator *>(pkObject)->m_kPoint3Value.x
        || m_kPoint3Value.y != static_cast<NiPoint3Interpolator *>(pkObject)->m_kPoint3Value.y
        || m_kPoint3Value.z != static_cast<NiPoint3Interpolator *>(pkObject)->m_kPoint3Value.z)
        return false;
    if ((m_spPoint3Data && !static_cast<NiPoint3Interpolator *>(pkObject)->m_spPoint3Data) || (!m_spPoint3Data
        && static_cast<NiPoint3Interpolator *>(pkObject)->m_spPoint3Data))
        return false;
    if (m_spPoint3Data && !m_spPoint3Data->IsEqual(static_cast<NiPoint3Interpolator *>(pkObject)->m_spPoint3Data))
        return false;
    return true;
}
