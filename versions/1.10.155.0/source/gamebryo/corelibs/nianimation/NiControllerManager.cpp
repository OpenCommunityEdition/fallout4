#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitset.h"

#undef BS_FILE
#define BS_FILE "NiControllerManager.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

bool NiControllerManager::CrossFade(NiControllerSequence *kSourceSequenceName, NiControllerSequence *kDestSequenceName, float fDuration,
                                    int iPriority, bool bStartOver, float fWeight, NiControllerSequence *kTimeSyncSeqName) {
    if (kSourceSequenceName->GetState() != NiControllerSequence::INACTIVE &&
        kDestSequenceName->GetState() == NiControllerSequence::INACTIVE) {
        kSourceSequenceName->Deactivate(fDuration, false);
        return kDestSequenceName->Activate(iPriority, bStartOver, fWeight, fDuration, kTimeSyncSeqName, false);
    }
    return false;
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

namespace CreateNS_NiControllerManager {

NiObject *Create() {
    return NiControllerManager::CreateObject();
}

}  // namespace CreateNS_NiControllerManager

NiObject *NiControllerManager::CreateObject() {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 1003);
    return new NiControllerManager;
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
