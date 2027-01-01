#include <float.h>
#include <intrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nistringpalette.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nianimation/nitextkeymatch.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nistringextradata.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiControllerSequence.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiControllerSequence::NiControllerSequence() : m_uiArraySize(0), m_uiArrayGrowBy(0), m_pkInterpArray(0), m_pkIDTagArray(0),
                                           m_fSeqWeight(1.0f), m_eCycleType(NiTimeController::LOOP), m_fFrequency(1.0f),
                                           m_fBeginKeyTime(FLT_MAX), m_fEndKeyTime(-FLT_MAX), m_fLastTime(-FLT_MAX),
                                           m_fWeightedLastTime(-FLT_MAX), m_fLastScaledTime(-FLT_MAX), m_pkOwner(0), m_eState(INACTIVE),
                                           m_fOffset(-FLT_MAX), m_fStartTime(-FLT_MAX), m_fEndTime(-FLT_MAX), m_fDestFrame(-FLT_MAX),
                                           m_pkPartnerSequence(0), m_pkAccumRoot(0), ssCurAnimNIdx(-1), spAnimNotesA(0), usNumNotes(0),
                                           bRemovableObjects(false) {}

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

float NiControllerSequence::GetTimeAt(const BSFixedString &kTextKey, float fCurrentTime) {
    NiTextKeyMatch kMatchObject(kTextKey);
    return GetTimeAt(&kMatchObject, fCurrentTime);
}

float NiControllerSequence::GetTimeAt(NiTextKeyMatch *pkMatchObject, float fCurrentTime) {
    float fMatchFrame = m_fBeginKeyTime;
    float fCurrentFrame = ComputeScaledTime(fCurrentTime + m_fOffset, false);
    bool bFirstMatch = !m_eCycleType;
    bool bFoundMatch = false;
    if (m_spTextKeys) {
        unsigned int uiNumKeys;
        NiTextKey *pkKeys = m_spTextKeys->GetKeys(uiNumKeys);
        bool bAhead = false;
        for (unsigned int i = 0; i < uiNumKeys; ++i) {
            if (pkMatchObject->IsKeyMatch(pkKeys[i].GetText())) {
                float fUnscaledTime = pkKeys[i].GetTime();
                bFoundMatch = true;
                if (fUnscaledTime >= fCurrentFrame) {
                    fMatchFrame = fUnscaledTime;
                    bAhead = true;
                    break;
                }
                if (bFirstMatch) {
                    fMatchFrame = fUnscaledTime;
                    bFirstMatch = false;
                }
            }
        }
        if (bFoundMatch) {
            if (!bAhead && !m_eCycleType)
                fMatchFrame += m_fEndKeyTime - m_fBeginKeyTime;
            return (fMatchFrame - fCurrentFrame) / m_fFrequency + fCurrentTime;
        }
    }
    return -FLT_MAX;
}

float NiControllerSequence::GetKeyTimeAtDivFreq(const BSFixedString &kTextKey) const {
    float fTime = GetKeyTimeAt(kTextKey);
    float fValue = -FLT_MAX;
    if (fTime == fValue)
        return fValue;
    else
        return TimeDivFreq(fTime);
}

unsigned int NiControllerSequence::AddInterpolator(NiInterpolator *pkInterpolator, const NiControllerSequence::IDTag &kIDTag,
    unsigned char ucPriority) {
    unsigned int uiIndex = m_uiArraySize;
    unsigned int index = 0;
    while (index < uiIndex && m_pkInterpArray[index].m_spInterpolator)
        ++index;
    if (index == uiIndex) {
        if (!ReallocateArrays())
            return -1;
    }
    InterpArrayItem *items = m_pkInterpArray;
    items[index].m_spInterpolator = pkInterpolator;
    IDTag *destTag = &m_pkIDTagArray[index];
    *destTag = kIDTag;
    m_pkInterpArray[index].m_ucPriority = ucPriority;
    return index;
}

void NiControllerSequence::ChangeBlendInterpolator(NiAVObject *apRoot) {
    NiTimeController *controller = apRoot->GetController(&NiMultiTargetTransformController::ms_RTTI);
    if (controller) {
        controller->IncRefCount();
        NiAVObjectPalette *pkObjectPalette = m_pkOwner->GetObjectPalette();
        for (unsigned int ui = 0; ui < m_uiArraySize; ++ui) {
            NiAVObject *pav = pkObjectPalette->GetAVObject(m_pkIDTagArray[ui].GetAVObjectName());
            if (pav) {
                int n = static_cast<NiMultiTargetTransformController *>(controller)->GetArrayCount();
                unsigned short us = 0;
                if (n > 0) {
                    for (; us < n; ++us) {
                        if (static_cast<NiMultiTargetTransformController *>(controller)->GetInterpolatorTarget(us) == pav) {
                            if (us != NiInterpController::INVALID_INDEX)
                                m_pkInterpArray[ui].m_pkBlendInterp = static_cast<NiMultiTargetTransformController *>(controller)->GetBlendInterpolator(us);
                            break;
                        }
                    }
                }
            }
        }
        controller->DecRefCount();
    }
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

bool NiControllerSequence::StartBlend(NiControllerSequence *pkDestSequence, float fDuration, const char *pcDestTextKey, int iPriority,
    float fSourceWeight, float fDestWeight, NiControllerSequence *pkTimeSyncSeq) {
    float fDestFrame = 0.0f;
    if (pcDestTextKey) {
        float fKeyTime = pkDestSequence->GetKeyTimeAt(BSFixedString(pcDestTextKey));
        if (fKeyTime != -FLT_MAX)
            fDestFrame = fKeyTime;
    }
    return StartBlend(pkDestSequence, fDuration, fDestFrame, iPriority, fSourceWeight, fDestWeight, pkTimeSyncSeq);
}

void NiControllerSequence::AttachInterpolators(char cPriority) {
    unsigned int ui = 0;
    if (ui < m_uiArraySize) {
        float scale = 1.0f;
        do {
            InterpArrayItem *e = &m_pkInterpArray[ui];
            if (e->m_spInterpolator && e->m_pkBlendInterp) {
                int idx = e->m_ucPriority == 255 ? cPriority : e->m_ucPriority;
                e->m_ucBlendIdx = e->m_pkBlendInterp->AddInterpInfo(e->m_spInterpolator, m_fSeqWeight, idx, scale);
            }
            ++ui;
        } while (ui < m_uiArraySize);
    }
}

void NiControllerSequence::DetachInterpolators() {
    for (unsigned int ui = 0; ui < m_uiArraySize; ++ui) {
        InterpArrayItem *entry = &m_pkInterpArray[ui];
        if (entry->m_pkBlendInterp)
            entry->m_pkBlendInterp->RemoveInterpInfo(entry->m_ucBlendIdx);
    }
}

float NiControllerSequence::ComputeScaledTime(float fTime, bool bStoreLastTime) {
    float fDeltaTime = m_fWeightedLastTime;
    float fScaledTime;
    if (m_fLastTime == -FLT_MAX) {
        fDeltaTime = 0.0f;
        fScaledTime = fTime;
    } else {
        fScaledTime = fTime - m_fLastTime;
    }
    fDeltaTime += fScaledTime * m_fFrequency;
    float fWeightedLastTime = fDeltaTime;
    switch (m_eCycleType) {
    case NiTimeController::LOOP: {
        float fSpan = m_fEndKeyTime - m_fBeginKeyTime;
        if (fSpan != 0.0f) {
            float fdeltaTime = fWeightedLastTime - m_fBeginKeyTime;
            if (fdeltaTime != fSpan)
                fWeightedLastTime = NiFmod(fdeltaTime, fSpan) + m_fBeginKeyTime;
            else
                fWeightedLastTime = m_fEndKeyTime;
            if (fWeightedLastTime < m_fBeginKeyTime)
                fWeightedLastTime += fSpan;
        } else {
            fWeightedLastTime = m_fBeginKeyTime;
        }
        break;
    }
    case NiTimeController::CLAMP:
        break;
    default:
        break;
    }
    if (fWeightedLastTime > m_fEndKeyTime) {
        fWeightedLastTime = m_fEndKeyTime;
    } else if (fWeightedLastTime < m_fBeginKeyTime)
        fWeightedLastTime = m_fBeginKeyTime;
    if (bStoreLastTime) {
        m_fWeightedLastTime = fDeltaTime;
        m_fLastTime = fTime;
        m_fLastScaledTime = fWeightedLastTime;
    }
    return fWeightedLastTime;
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

bool NiControllerSequence::InterpArrayItem::IsEqual(const NiControllerSequence::InterpArrayItem &kDest) {
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator) || (m_spInterpolator
        && kDest.m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator)))
        return false;
    if ((m_spInterpCtlr && !kDest.m_spInterpCtlr) || (!m_spInterpCtlr && kDest.m_spInterpCtlr))
        return false;
    if (m_spInterpCtlr && kDest.m_spInterpCtlr && !m_spInterpCtlr->IsEqual(kDest.m_spInterpCtlr))
        return false;
    if (m_ucPriority != kDest.m_ucPriority)
        return false;
    return true;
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

bool NiControllerSequence::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    if (!(m_kName == static_cast<NiControllerSequence *>(pkObject)->m_kName || !BSstricmp(m_kName.QString(),
        static_cast<NiControllerSequence *>(pkObject)->m_kName.QString()))
        || m_uiArraySize != static_cast<NiControllerSequence *>(pkObject)->m_uiArraySize
        || m_uiArrayGrowBy != static_cast<NiControllerSequence *>(pkObject)->m_uiArrayGrowBy)
        return false;
    for (unsigned int ui = 0; ui < m_uiArraySize; ++ui) {
        if (!m_pkInterpArray[ui].IsEqual(static_cast<NiControllerSequence *>(pkObject)->m_pkInterpArray[ui]))
            return false;
        if (!(m_pkIDTagArray[ui].GetAVObjectName() == static_cast<NiControllerSequence *>(pkObject)->m_pkIDTagArray[ui].GetAVObjectName() && m_pkIDTagArray[ui].GetPropertyType() == static_cast<NiControllerSequence *>(pkObject)->m_pkIDTagArray[ui].GetPropertyType() && m_pkIDTagArray[ui].GetCtlrType() == static_cast<NiControllerSequence *>(pkObject)->m_pkIDTagArray[ui].GetCtlrType() && m_pkIDTagArray[ui].GetCtlrID() == static_cast<NiControllerSequence *>(pkObject)->m_pkIDTagArray[ui].GetCtlrID() && m_pkIDTagArray[ui].GetInterpolatorID() == static_cast<NiControllerSequence *>(pkObject)->m_pkIDTagArray[ui].GetInterpolatorID()))
            return false;
    }
    if (m_fSeqWeight != static_cast<NiControllerSequence *>(pkObject)->m_fSeqWeight)
        return false;
    if (m_spTextKeys && !static_cast<NiControllerSequence *>(pkObject)->m_spTextKeys)
        return false;
    if (!m_spTextKeys && static_cast<NiControllerSequence *>(pkObject)->m_spTextKeys)
        return false;
    if (m_spTextKeys && static_cast<NiControllerSequence *>(pkObject)->m_spTextKeys
        && !m_spTextKeys->IsEqual(static_cast<NiControllerSequence *>(pkObject)->m_spTextKeys))
        return false;
    if (m_eCycleType != static_cast<NiControllerSequence *>(pkObject)->m_eCycleType
        || m_fFrequency != static_cast<NiControllerSequence *>(pkObject)->m_fFrequency
        || m_fBeginKeyTime != static_cast<NiControllerSequence *>(pkObject)->m_fBeginKeyTime
        || m_fEndKeyTime != static_cast<NiControllerSequence *>(pkObject)->m_fEndKeyTime)
        return false;
    if (m_pkOwner && !static_cast<NiControllerSequence *>(pkObject)->m_pkOwner)
        return false;
    if (!m_pkOwner && static_cast<NiControllerSequence *>(pkObject)->m_pkOwner)
        return false;
    if (m_pkOwner && static_cast<NiControllerSequence *>(pkObject)->m_pkOwner
        && !m_pkOwner->IsEqual(static_cast<NiControllerSequence *>(pkObject)->m_pkOwner))
        return false;
    if (m_kAccumRootName != static_cast<NiControllerSequence *>(pkObject)->m_kAccumRootName)
        return false;
    return true;
}

void NiControllerSequence::SetPriority(unsigned int aiIndex, NiAVObject *apRoot) {
    if (aiIndex >= m_uiArraySize)
        return;
    long priority = 0;
    if (!apRoot)
        apRoot = m_pkAccumRoot;
    if (apRoot) {
        const char *pname = m_pkIDTagArray[aiIndex].GetAVObjectName().QString();
        if (pname) {
            NiAVObject *pobj = apRoot->GetObjectByName(BSFixedString(pname));
            if (pobj) {
                NiExtraData *pkUserProps = pobj->GetExtraData(BSFixedString("UPB"));
                if (!pkUserProps && (IsKindOf(&BSGeometry::ms_RTTI, pobj) || !BSstricmp(&pname[6], "NonAccum"))) {
                    const NiNode *pnode = pobj->GetParent();
                    if (pnode)
                        pkUserProps = const_cast<NiNode *>(pnode)->GetExtraData(BSFixedString("UPB"));
                }
                if (pkUserProps) {
                    const char *pstr = static_cast<NiStringExtraData *>(pkUserProps)->GetValue().QString();
                    if (pstr) {
                        const char *pbsp = static_cast<const char *>(strstr(pstr, "BSPriority#"));
                        if (pbsp)
                            priority = strtol(&pbsp[11], 0, 10);
                    }
                }
            }
        }
    }
    if (m_pkInterpArray[aiIndex].m_ucPriority == 255)
        m_pkInterpArray[aiIndex].m_ucPriority = priority;
}
