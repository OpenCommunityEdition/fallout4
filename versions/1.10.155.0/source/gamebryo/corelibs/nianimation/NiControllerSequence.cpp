#include <float.h>
#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nistringpalette.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiControllerSequence.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

void NiControllerSequence::RemoveInterpolator(unsigned int uiIndex) {
    NiInterpolator *pInterpolator = m_pkInterpArray[uiIndex].m_spInterpolator;
    if (pInterpolator)
        pInterpolator->IncRefCount();
    m_pkInterpArray[uiIndex].ClearValues();
    m_pkIDTagArray[uiIndex].ClearValues();
    if (pInterpolator) {
        pInterpolator->IncRefCount();
        pInterpolator->DecRefCount();
        pInterpolator->DecRefCount();
    }
}

void NiControllerSequence::RemoveInterpolator(unsigned int uiIndex, NiPointer<NiInterpolator> &aspInterpolator) {
    NiInterpolator *pInterpolator = m_pkInterpArray[uiIndex].m_spInterpolator;
    if (pInterpolator)
        pInterpolator->IncRefCount();
    m_pkInterpArray[uiIndex].ClearValues();
    m_pkIDTagArray[uiIndex].ClearValues();
    aspInterpolator = pInterpolator;
    if (pInterpolator)
        pInterpolator->DecRefCount();
}

void NiControllerSequence::ReplaceInterpolatorAt(NiInterpolator *pkInterp, unsigned int uiIndex) {
    m_pkInterpArray[uiIndex].m_spInterpolator = pkInterp;
}

void NiControllerSequence::RemoveNameControllerPair(unsigned int uiIndex) {
    RemoveInterpolator(uiIndex);
}

void NiControllerSequence::GetObjectNameAt(unsigned int uiIndex, char *pcObjectName) const {
    if (!pcObjectName)
        return;
    if (!m_pkInterpArray[uiIndex].m_spInterpolator) {
        *pcObjectName = '\0';
        return;
    }
    NiControllerSequence::IDTag *entry = &m_pkIDTagArray[uiIndex];
    unsigned __int64 uiStrLen = strlen(entry->GetAVObjectName().QString()) + 1;
    if (entry->GetPropertyType().QString()) {
        uiStrLen += static_cast<unsigned int>(strlen(entry->GetPropertyType().QString())) + 6;
        BSsprintf(pcObjectName, uiStrLen, "%s\n%s%s", entry->GetAVObjectName().QString(), "PROP\n", entry->GetPropertyType().QString());
    } else {
        BSstrcpy(pcObjectName, uiStrLen, entry->GetAVObjectName().QString());
    }
}

float NiControllerSequence::GetKeyTimeAtDivFreq(const BSFixedString &kTextKey) const {
    float fTime = GetKeyTimeAt(kTextKey);
    float fValue = -FLT_MAX;
    if (fTime == fValue)
        return fValue;
    else
        return TimeDivFreq(fTime);
}

void NiControllerSequence::ClearTargets() {
    if (m_eState != INACTIVE)
        Deactivate(0.0f, false);
    for (unsigned int i = 0; i < m_uiArraySize; ++i) {
        m_pkInterpArray[i].m_spInterpCtlr = 0;
        m_pkInterpArray[i].m_pkBlendInterp = 0;
    }
}

bool NiControllerSequence::Deactivate(float fEaseOutTime, bool bTransition) {
    if (!m_eState)
        return false;
    if (fEaseOutTime > 0.0f) {
        m_fEndTime = fEaseOutTime;
        m_fStartTime = -FLT_MAX;
        m_eState = static_cast<NiControllerSequence::AnimState>(bTransition ? 4 : 3);
        return true;
    }
    if (m_fLastTime != -FLT_MAX)
        m_fOffset += m_fWeightedLastTime / m_fFrequency - m_fLastTime;
    if (m_eState == TRANSDEST && m_pkOwner)
        m_pkOwner->StopTransSourceSequence(0.0f);
    m_fDestFrame = -FLT_MAX;
    m_eState = INACTIVE;
    m_pkPartnerSequence = 0;
    DetachInterpolators();
    return true;
}

bool NiControllerSequence::VerifyDependencies(NiControllerSequence *pkSequence) {
    NiControllerSequence *pkPartnerSequence = pkSequence->m_pkPartnerSequence;
    while (pkPartnerSequence) {
        if (pkPartnerSequence == this)
            return false;
        pkPartnerSequence = pkPartnerSequence->m_pkPartnerSequence;
    }
    return true;
}

bool NiControllerSequence::CanSyncTo(NiControllerSequence *pkTargetSequence) {
    if (pkTargetSequence) {
        NiControllerSequence *pkPartnerSequence = pkTargetSequence->m_pkPartnerSequence;
        if (!pkPartnerSequence || (pkPartnerSequence != this && VerifyDependencies(pkPartnerSequence))) {
            if (VerifyMatchingMorphKeys(pkTargetSequence))
                return true;
        }
    }
    return false;
}

NiObject *NiControllerSequence::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 2044);
    NiControllerSequence *pControllerSequence = new NiControllerSequence;
    CopyMembers(pControllerSequence, kCloning);
    return pControllerSequence;
}

void NiControllerSequence::InterpArrayItem::RegisterStreamables(NiStream &kStream) {
    if (m_spInterpolator)
        m_spInterpolator->RegisterStreamables(kStream);
    if (m_spInterpCtlr)
        m_spInterpCtlr->RegisterStreamables(kStream);
}

void NiControllerSequence::InterpArrayItem::SaveBinary(NiStream &kStream) {
    kStream.SaveLinkID(m_spInterpolator);
    kStream.SaveLinkID(m_spInterpCtlr);
    NiBinaryStream *pBinaryStream = &kStream.Ostr();
    pBinaryStream->Write(&m_ucPriority, 1);
}

void NiControllerSequence::InterpArrayItem::LoadBinary(NiStream &kStream) {
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spInterpolator = static_cast<NiInterpolator *>(pResolveLinkID);
    NiObject *pResolveLinkID2 = kStream.ResolveLinkID();
    m_spInterpCtlr = static_cast<NiInterpController *>(pResolveLinkID2);
    NiStreamLoadBinary(kStream, m_ucPriority);
}

void NiControllerSequence::IDTag::RegisterStreamables(NiStream &kStream) {
    kStream.RegisterFixedString(m_kAVObjectName);
    kStream.RegisterFixedString(m_kPropertyType);
    kStream.RegisterFixedString(m_kCtlrType);
    kStream.RegisterFixedString(m_kCtlrID);
    kStream.RegisterFixedString(m_kInterpolatorID);
}

void NiControllerSequence::IDTag::SaveBinary(NiStream &kStream) {
    kStream.SaveFixedString(m_kAVObjectName);
    kStream.SaveFixedString(m_kPropertyType);
    kStream.SaveFixedString(m_kCtlrType);
    kStream.SaveFixedString(m_kCtlrID);
    kStream.SaveFixedString(m_kInterpolatorID);
}

void NiControllerSequence::IDTag::LoadBinary(NiStream &kStream, void *&) {
    kStream.LoadFixedString(m_kAVObjectName);
    kStream.LoadFixedString(m_kPropertyType);
    kStream.LoadFixedString(m_kCtlrType);
    kStream.LoadFixedString(m_kCtlrID);
    kStream.LoadFixedString(m_kInterpolatorID);
}

bool NiControllerSequence::IDTag::IsEqual(const NiControllerSequence::IDTag &kDest) {
    return m_kAVObjectName == kDest.m_kAVObjectName && m_kPropertyType == kDest.m_kPropertyType && m_kCtlrType == kDest.m_kCtlrType &&
        m_kCtlrID == kDest.m_kCtlrID && m_kInterpolatorID == kDest.m_kInterpolatorID;
}

namespace CreateNS_NiControllerSequence {

NiObject *Create() {
    return NiControllerSequence::CreateObject();
}

}  // namespace CreateNS_NiControllerSequence

NiObject *NiControllerSequence::CreateObject() {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 2488);
    return new NiControllerSequence;
}

void NiControllerSequence::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
    if (m_spDeprecatedStringPalette) {
        for (unsigned int i = 0; i < m_uiArraySize; ++i)
            m_pkIDTagArray[i].HandleDeprecatedExtraData(m_spDeprecatedStringPalette, kStream);
        m_spDeprecatedStringPalette = 0;
    }
}
