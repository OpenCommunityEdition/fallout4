#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.local.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptSoundCallbackMgr.cpp"

namespace GameScript { namespace SoundMgrInternal {

WaitingOnSoundScripts::WaitingOnSoundScripts() {}

void WaitingOnSoundScripts::AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    kScripts.Add(SuspendedScript(auiStackID, apVM));
}

void WaitingOnSoundScripts::ResumeAllScripts(const BSScript::Variable &akRetVal) {
    for (unsigned int uiCurScript = 0; uiCurScript < kScripts.QSize(); ++uiCurScript) {
        SuspendedScript *pScript = &kScripts[uiCurScript];
        pScript->pVM->ReturnFromLatent(pScript->uiStackID, akRetVal);
    }
    kScripts.Clear(true);
}

bool WaitingOnSoundScripts::Save(BSStorage &arkStorage) const {
    return SaveSuspendedScriptArray(arkStorage, kScripts);
}

bool WaitingOnSoundScripts::Load(const BSStorage &akStorage) {
    return LoadSuspendedScriptArray(akStorage, kScripts);
}

SaveSoundCallbacksFunctor::SaveSoundCallbacksFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveSoundCallbacksFunctor::QSuccess() const {
    return bSuccess;
}

BSContainer::ForEachResult SaveSoundCallbacksFunctor::operator()(unsigned int auiSoundID,
                                                                 const BSTSmartPointer<WaitingOnSoundScripts> &akWaiting) {
    bSuccess = bSuccess && rkStorage.Write(auiSoundID) == BSStorageDefs::NONE;
    bSuccess = bSuccess && akWaiting && akWaiting->Save(rkStorage);
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}

}}  // namespace GameScript::SoundMgrInternal

namespace GameScript {

bool SoundCallbackMgr::WaitForSoundFinished(BSSoundHandle &arHandle, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 114);
    bool bRetVal = false;
    unsigned int uiHandleID = arHandle.GetID();
    BSAutoLock<BSSpinLock> kLock(kWaitingOnSoundFinishedLock);
    BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts> pWaitingScripts;
    if (!kWaitingOnSoundFinished.GetAt(uiHandleID, pWaitingScripts) || !pWaitingScripts) {
        pWaitingScripts = BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts>(new SoundMgrInternal::WaitingOnSoundScripts);
        kWaitingOnSoundFinished.SetAt(uiHandleID, pWaitingScripts);
    }
    if (pWaitingScripts) {
        bRetVal = true;
        pWaitingScripts->AddWaitingScript(auiStackID, apVM);
        arHandle.SetCompletionCallback(SoundCompletionCallback, reinterpret_cast<void *>(static_cast<unsigned __int64>(uiHandleID)));
    }
    return bRetVal;
}

void SoundCallbackMgr::HandleSoundCompletion(unsigned int auiSoundHandleID, bool abSucceeded) {
    BSAutoLock<BSSpinLock> kLock(kWaitingOnSoundFinishedLock);
    BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts> pWaitingScripts;
    if (kWaitingOnSoundFinished.GetAt(auiSoundHandleID, pWaitingScripts) && pWaitingScripts) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 142);
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        QGlobalScriptVM(pVM);
        pWaitingScripts->ResumeAllScripts(BSScript::TypeTraits<bool>::CreateVarFromValue(abSucceeded, *pVM));
        kWaitingOnSoundFinished.Remove(auiSoundHandleID);
    }
}

SoundCallbackMgr::SoundCallbackMgr() {}

SoundCallbackMgr::~SoundCallbackMgr() {}

void SoundCallbackMgr::SoundCompletionCallback(void *apContext, bool abSucceeded) {
    QInstance().HandleSoundCompletion(static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(apContext)), abSucceeded);
}

bool SoundCallbackMgr::SaveGame(BSStorage &arkStorage) const {
    BSAutoLock<BSSpinLock> kLock(kWaitingOnSoundFinishedLock);
    bool bRetVal = arkStorage.Write(kWaitingOnSoundFinished.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SoundMgrInternal::SaveSoundCallbacksFunctor kFunctor(arkStorage);
        kWaitingOnSoundFinished.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

// Sounds do not go on after a load: the scripts that waited for them go on at once.
bool SoundCallbackMgr::LoadGame(const BSStorage &akStorage) {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    unsigned int uiCount = 0;
    bool bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
        unsigned int uiSoundID;
        bRetVal = akStorage.Read(uiSoundID) == BSStorageDefs::NONE;
        if (bRetVal) {
            SoundMgrInternal::WaitingOnSoundScripts tempCallbacks;
            bRetVal = tempCallbacks.Load(akStorage);
            if (bRetVal)
                tempCallbacks.ResumeAllScripts(BSScript::TypeTraits<bool>::CreateVarFromValue(false, *pVM));
        }
    }
    return bRetVal;
}

void SoundCallbackMgr::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 214);
    BSAutoLock<BSSpinLock> kLock(kWaitingOnSoundFinishedLock);
    kWaitingOnSoundFinished.Clear(false);
}

}  // namespace GameScript
