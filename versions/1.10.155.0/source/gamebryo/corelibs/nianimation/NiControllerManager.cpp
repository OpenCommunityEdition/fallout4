#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/bsanimnotelistener.h"
#include "gamebryo/corelibs/nianimation/niblendaccumtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitset.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiControllerManager.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiControllerManager::~NiControllerManager() {
    m_kSequenceArray.RemoveAll();
    BSAnimNoteListener *listener = pListener;
    m_kTempBlendSeqs.RemoveAll();
    delete listener;
}

void NiControllerManager::Update(NiUpdateData &UpdateData) {
    if (!GetActive())
        return;
    for (unsigned int ui = 0; ui < m_kActiveSequences.GetSize(); ++ui) {
        NiControllerSequence *pkSequence = m_kActiveSequences.GetAt(ui);
        pkSequence->Update(UpdateData.fTime, true);
        if (!pkSequence->GetState()) {
            m_kActiveSequences.RemoveAt(ui);
            --ui;
        }
    }
}

bool NiControllerManager::CrossFade(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName, float fDuration,
    int iPriority, bool bStartOver, float fWeight, const BSFixedString &kTimeSyncSeqName) {
    NiControllerSequence *pkSource;
    if (m_kStringMap.GetAt(kSourceSequenceName, pkSource)) {
        NiControllerSequence *pkDest;
        if (m_kStringMap.GetAt(kDestSequenceName, pkDest)) {
            if (kTimeSyncSeqName.QString()) {
                NiControllerSequence *pkTimeSyncSeq;
                if (!m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
                    return false;
                return CrossFade(pkSource, pkDest, fDuration, iPriority, bStartOver, fWeight, pkTimeSyncSeq);
            }
            return CrossFade(pkSource, pkDest, fDuration, iPriority, bStartOver, fWeight, 0);
        }
    }
    return false;
}

bool NiControllerManager::CrossFade(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fDuration,
                                    int iPriority, bool bStartOver, float fWeight, NiControllerSequence *kTimeSyncSeqName) {
    if (kSourceSequenceName->GetState() != NiControllerSequence::INACTIVE &&
        kDestSequenceName->GetState() == NiControllerSequence::INACTIVE) {
        kSourceSequenceName->Deactivate(fDuration, false);
        return kDestSequenceName->Activate(iPriority, bStartOver, fWeight, fDuration, kTimeSyncSeqName, false);
    }
    return false;
}

bool NiControllerManager::BlendFromSequence(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName,
    float fDuration, const BSFixedString &kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight,
    const BSFixedString &kTimeSyncSeqName) {
    NiControllerSequence *pkSource;
    NiControllerSequence *pkDest;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSource) || !m_kStringMap.GetAt(kDestSequenceName, pkDest))
        return false;
    NiControllerSequence *pkTimeSyncSeq = 0;
    if (kTimeSyncSeqName.QString() && !m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
        return false;
    return BlendFromSequence(pkSource, pkDest, fDuration, kDestTextKey, iPriority, fSourceWeight, fDestWeight, pkTimeSyncSeq);
}

bool NiControllerManager::BlendFromSequence(const BSFixedString &kSourceSequenceName, const BSFixedString &kDestSequenceName,
    float fDuration, float fDestFrame, int iPriority, float fSourceWeight, float fDestWeight, const BSFixedString &kTimeSyncSeqName) {
    NiControllerSequence *pkSource;
    NiControllerSequence *pkDest;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSource) || !m_kStringMap.GetAt(kDestSequenceName, pkDest))
        return false;
    NiControllerSequence *pkTimeSyncSeq = 0;
    if (kTimeSyncSeqName.QString() && !m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
        return false;
    return BlendFromSequence(pkSource, pkDest, fDuration, fDestFrame, iPriority, fSourceWeight, fDestWeight, pkTimeSyncSeq);
}

bool NiControllerManager::StopBlendFromSequence(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName,
                                                float fEaseOutTime) {
    kSourceSequenceName->Deactivate(fEaseOutTime, true);
    kDestSequenceName->Deactivate(fEaseOutTime, true);
    return true;
}

bool NiControllerManager::Morph(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fDuration,
                                int iPriority, float fSourceWeight, float fDestWeight) {
    return kSourceSequenceName->StartMorph(kDestSequenceName, fDuration, iPriority, fSourceWeight, fDestWeight);
}

bool NiControllerManager::StopMorph(NiControllerSequence *pkSourceSequence, NiControllerSequence *pkDestSequence, float fEaseOutTime) {
    pkSourceSequence->Deactivate(fEaseOutTime, true);
    pkDestSequence->Deactivate(fEaseOutTime, true);
    return true;
}

void NiControllerManager::ClearCumulativeAnimations() {
    if (m_bCumulative) {
        for (unsigned int I = 0; I < m_kSequenceArray.GetSize(); ++I) {
            if (m_kSequenceArray.GetAt(I)) {
                NiControllerSequence *pkSequence = m_kSequenceArray.GetAt(I);
                NiAVObject *pkAccumRoot = pkSequence->GetAccumRoot();
                if (pkAccumRoot) {
                    NiTransformController *pkTransformCtlr = static_cast<NiTransformController *>(pkAccumRoot->GetController(&NiTransformController::ms_RTTI));
                    if (pkTransformCtlr) {
                        NiObject *pkInterp = pkTransformCtlr->GetInterpolator(0);
                        if (pkInterp) {
                            NiBlendAccumTransformInterpolator *pkAccumInterp = static_cast<NiBlendAccumTransformInterpolator *>(pkInterp->IsKindOf(&NiBlendAccumTransformInterpolator::ms_RTTI) ? pkInterp : 0);
                            if (pkAccumInterp)
                                pkAccumInterp->ClearAccumulatedTransform();
                        }
                    }
                }
                break;
            }
        }
    }
}

void NiControllerManager::SetAccumulatedTransform(const NiQuatTransform &kTransform) {
    if (!m_bCumulative)
        return;
    for (unsigned int I = 0; I < m_kSequenceArray.GetSize(); ++I) {
        if (m_kSequenceArray.GetAt(I)) {
            NiAVObject *pkAccumRoot = m_kSequenceArray.GetAt(I)->GetAccumRoot();
            if (!pkAccumRoot)
                return;
            NiTransformController *pkTransformCtlr = static_cast<NiTransformController *>(pkAccumRoot->GetController(&NiTransformController::ms_RTTI));
            if (!pkTransformCtlr)
                return;
            NiObject *controller = pkTransformCtlr->GetInterpolator(0);
            if (!controller)
                return;
            NiBlendAccumTransformInterpolator *pkAccumInterp = static_cast<NiBlendAccumTransformInterpolator *>(controller->IsKindOf(&NiBlendAccumTransformInterpolator::ms_RTTI) ? controller : 0);
            if (pkAccumInterp)
                pkAccumInterp->SetAccumulatedTransform(kTransform);
            return;
        }
    }
}

bool NiControllerManager::BlendFromPose(const BSFixedString &kSequenceName, const BSFixedString &kDestTextKey, float fDuration,
    int iPriority, const BSFixedString &kSequenceToSynchronize) {
    NiControllerSequence *pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;
    NiControllerSequence *pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString() && !m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
        return false;
    return BlendFromPose(pkSequence, kDestTextKey, fDuration, iPriority, pkSequenceToSynchronize);
}

bool NiControllerManager::BlendFromPose(const BSFixedString &kSequenceName, float fDestFrame, float fDuration, int iPriority,
    const BSFixedString &kSequenceToSynchronize) {
    NiControllerSequence *pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;
    NiControllerSequence *pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString()) {
        if (!m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
            return false;
    }
    return BlendFromPose(pkSequence, fDestFrame, fDuration, iPriority, pkSequenceToSynchronize);
}

bool NiControllerManager::BlendFromPose(NiControllerSequence *pkSequence, const BSFixedString &kDestTextKey, float fDuration,
    int iPriority, NiControllerSequence *pkSequenceToSynchronize) {
    NiControllerSequence *pkTempSequence = CreateTempBlendSequence(pkSequence, pkSequenceToSynchronize);
    const char *element = kDestTextKey.QString();
    bool flag = pkTempSequence->StartBlend(pkSequence, fDuration, element, iPriority, 1.0f, 1.0f, 0);
    return flag;
}

bool NiControllerManager::BlendFromPose(NiControllerSequence *pkSequence, float fDestFrame, float fDuration, int iPriority,
    NiControllerSequence *pkSequenceToSynchronize) {
    if (pkSequence->GetState())
        return false;
    NiControllerSequence *pkTempSequence = CreateTempBlendSequence(pkSequence, pkSequenceToSynchronize);
    bool flag = pkTempSequence->StartBlend(pkSequence, fDuration, fDestFrame, iPriority, 1.0f, 1.0f, 0);
    return flag;
}

bool NiControllerManager::StopBlendFromPose(NiControllerSequence *kSequenceName) {
    return false;
}

bool NiControllerManager::Sum(NiControllerSequence *pkSourceSequence, NiControllerSequence *pkDestSequence, float fWeight,
    int iPriority, float fEaseInTime) {
    if (pkSourceSequence->Activate(iPriority, false, fWeight, fEaseInTime, pkDestSequence, false) && pkDestSequence->Activate(iPriority,
        true, 1.0f - fWeight, fEaseInTime, 0, false))
        return true;
    return false;
}

bool NiControllerManager::StopSum(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fEaseOutTime) {
    kSourceSequenceName->Deactivate(fEaseOutTime, false);
    kDestSequenceName->Deactivate(fEaseOutTime, false);
    return true;
}

bool NiControllerManager::TargetIsRequiredType() const {
    NiObjectNET *child = m_pkTarget;
    if (!child)
        return false;
    NiRTTI *pkTmp = const_cast<NiRTTI *>(child->GetRTTI());
    if (!pkTmp)
        return false;
    do {
        if (pkTmp == &NiAVObject::ms_RTTI)
            return true;
        pkTmp = const_cast<NiRTTI *>(pkTmp->GetBaseRTTI());
    } while (pkTmp);
    return false;
}

NiObject *NiControllerManager::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 874);
    NiControllerManager *pControllerManager = new NiControllerManager;
    CopyMembers(pControllerManager, kCloning);
    return pControllerManager;
}

void NiControllerManager::SaveBinary(NiStream &kStream) {
    NiTimeController::SaveBinary(kStream);
    bool saveCumulative = m_bCumulative;
    NiStreamSaveBinary(kStream, saveCumulative);
    unsigned int uiNumSequences = m_kSequenceArray.GetSize();
    NiStreamSaveBinary(kStream, uiNumSequences);
    for (unsigned int ui = 0; ui < uiNumSequences; ++ui) {
        if (m_kSequenceArray.GetAt(ui))
            kStream.SaveLinkID(m_kSequenceArray.GetAt(ui));
    }
    kStream.SaveLinkID(m_spObjectPalette);
}

namespace CreateNS_NiControllerManager {

NiObject *Create() {
    return NiControllerManager::CreateObject();
}

}  // namespace CreateNS_NiControllerManager

NiObject *NiControllerManager::CreateObject() {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 1003);
    return new NiControllerManager;
}

void NiControllerManager::LinkObject(NiStream &kStream) {
    NiTimeController::LinkObject(kStream);
    unsigned int uiNumSequences = kStream.GetNumberOfLinkIDs();
    m_kSequenceArray.SetSize(uiNumSequences);
    unsigned __int64 uiValue = uiNumSequences;
    if (uiNumSequences) {
        unsigned __int64 cur = uiNumSequences;
        NiObject *result;
        do {
            result = kStream.GetObjectFromLinkID();
            AddSequence(static_cast<NiControllerSequence *>(result), BSFixedString::QEmptyString(), false);
            --cur;
        } while (cur);
        uiValue = cur;
    }
}

void NiControllerManager::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
    NiObjectNET *rsi = m_pkTarget;
    unsigned int ui = 0;
    if (ui < m_kSequenceArray.GetSize()) {
        do {
            NiControllerSequence *pkSequence = m_kSequenceArray.QBase()[ui];
            if (pkSequence)
                pkSequence->StoreTargets(static_cast<NiAVObject *>(rsi));
            ui += 1;
        } while (ui < m_kSequenceArray.GetSize());
    }
}

bool NiControllerManager::StopTransSourceSequence(float fEaseOutTime) {
    unsigned int ui = 0;
    if (m_kActiveSequences.GetSize() > 0) {
        do {
            NiControllerSequence *pkSequence = m_kActiveSequences.GetBase()[ui];
            if (pkSequence->GetState() == NiControllerSequence::TRANSSOURCE)
                pkSequence->Deactivate(fEaseOutTime, false);
            ++ui;
        } while (ui < m_kActiveSequences.GetSize());
    }
    return false;
}

NiControllerManager *NiControllerManager::GetNiControllerManager(const NiObjectNET *apObject) {
    NiControllerManager *pmanager = 0;
    if (apObject) {
        for (NiTimeController *pcon = apObject->GetControllers(); pcon; pcon = pcon->GetNext()) {
            pmanager = pcon->IsNiControllerManager();
            if (pmanager)
                break;
        }
    }
    return pmanager;
}
