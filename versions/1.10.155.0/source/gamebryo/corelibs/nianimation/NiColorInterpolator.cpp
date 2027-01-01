#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiColorInterpolator::NiColorInterpolator(NiColorData *pkColorData) : m_kColorValue(INVALID_COLORA), m_spColorData(pkColorData),
    m_uiLastIdx(0) {
}

NiColorInterpolator::NiColorInterpolator(NiColorA kPoseValue) : m_kColorValue(kPoseValue), m_uiLastIdx(0) {
}

bool NiColorInterpolator::IsColorAValueSupported() const {
    return true;
}

unsigned short NiColorInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiColorInterpolator::GetKeyCount(unsigned short usChannel) const {
    if (!m_spColorData)
        return 0;
    return m_spColorData->GetNumKeys();
}

NiAnimationKey::KeyContent NiColorInterpolator::GetKeyContent(unsigned short usChannel) const {
    return NiAnimationKey::COLORKEY;
}

bool NiColorInterpolator::GetChannelPosed(unsigned short usChannel) const {
    if (m_spColorData)
        return false;
    if (INVALID_COLORA == m_kColorValue)
        return false;
    return true;
}

void NiColorInterpolator::Collapse() {
    if (m_spColorData) {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey *pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
        if (!uiNumKeys) {
            m_spColorData = 0;
            m_kColorValue = INVALID_COLORA;
        } else {
            NiColorA firstColor = pkKeys->GetKeyAt(0, ucSize)->GetColor();
            bool bCollapse;
            if (uiNumKeys == 1) {
                bCollapse = true;
            } else if (eType == NiAnimationKey::LINKEY || eType == NiAnimationKey::STEPKEY) {
                bCollapse = true;
                for (unsigned int ui = 1; bCollapse && ui < uiNumKeys; ++ui) {
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetColor() != firstColor)
                        bCollapse = false;
                }
            } else {
                bCollapse = false;
            }
            if (bCollapse) {
                m_spColorData = 0;
                m_kColorValue = firstColor;
            }
        }
    }
}

void NiColorInterpolator::SetPoseValue(NiColorA kPoseValue) {
    m_spColorData = 0;
    m_kColorValue = kPoseValue;
}

void NiColorInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spColorData)
        m_spColorData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

NiInterpolator *NiColorInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) {
    NiInterpolator *sequenceInterpolator = NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime);
    if (m_spColorData && sequenceInterpolator) {
        NiPointer<NiColorData> spnewColorData;
        m_spColorData->GetSequenceData(aStartTime, aEndTime, spnewColorData);
        static_cast<NiColorInterpolator *>(sequenceInterpolator)->SetColorData(spnewColorData);
        static_cast<NiColorInterpolator *>(sequenceInterpolator)->m_uiLastIdx = 0;
    }
    return sequenceInterpolator;
}

bool NiColorInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) {
    if (!TimeHasChanged(fTime)) {
        kValue = m_kColorValue;
        if (INVALID_COLORA == m_kColorValue)
            return false;
        return true;
    }
    if (m_spColorData) {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey *pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
            m_kColorValue = NiColorKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);
    }
    if (INVALID_COLORA == m_kColorValue)
        return false;
    kValue = m_kColorValue;
    m_fLastTime = fTime;
    return true;
}

void NiColorInterpolator::CopyMembers(NiColorInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kColorValue = m_kColorValue;
    pkDest->m_spColorData = m_spColorData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

namespace CreateNS_NiColorInterpolator {

NiObject *Create() {
    return NiColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiColorInterpolator

void NiColorInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    m_kColorValue.LoadBinary(kStream);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spColorData = static_cast<NiColorData *>(pResolveLinkID);
}

void NiColorInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiColorInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spColorData)
        m_spColorData->RegisterStreamables(kStream);
    return true;
}

void NiColorInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    m_kColorValue.SaveBinary(kStream);
    kStream.SaveLinkID(m_spColorData);
}

bool NiColorInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiKeyBasedInterpolator::IsEqual(pkObject) || m_kColorValue.r != static_cast<NiColorInterpolator *>(pkObject)->m_kColorValue.r
        || m_kColorValue.g != static_cast<NiColorInterpolator *>(pkObject)->m_kColorValue.g
        || m_kColorValue.b != static_cast<NiColorInterpolator *>(pkObject)->m_kColorValue.b
        || m_kColorValue.a != static_cast<NiColorInterpolator *>(pkObject)->m_kColorValue.a)
        return false;
    if ((m_spColorData && !static_cast<NiColorInterpolator *>(pkObject)->m_spColorData) || (!m_spColorData
        && static_cast<NiColorInterpolator *>(pkObject)->m_spColorData))
        return false;
    if (m_spColorData && !m_spColorData->IsEqual(static_cast<NiColorInterpolator *>(pkObject)->m_spColorData))
        return false;
    return true;
}
