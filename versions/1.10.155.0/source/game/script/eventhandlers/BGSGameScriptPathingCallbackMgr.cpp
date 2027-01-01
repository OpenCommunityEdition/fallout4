#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bspathfinding/bspatheventmanager.h"
#include "bsscript/bsscripttypetraits.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.local.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptPathingCallbackMgr.cpp"

namespace GameScript { namespace {

SavePathingCallbackFunctor::SavePathingCallbackFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SavePathingCallbackFunctor::QSuccess() const {
    return bSuccess;
}

BSContainer::ForEachResult SavePathingCallbackFunctor::operator()(const unsigned int &auiID, const Internal::LatentPathingCallback &akCallback) {
    bSuccess = bSuccess && rkStorage.Write(auiID) == BSStorageDefs::NONE;
    bSuccess = bSuccess && akCallback.Save(rkStorage);
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}

}}  // namespace GameScript

namespace GameScript { namespace Internal {

LatentPathingCallback::LatentPathingCallback() : uiStackID(0) {}

LatentPathingCallback::LatentPathingCallback(unsigned int auiStackID, BSScript::IVirtualMachine *apVM) : uiStackID(auiStackID), spVM(apVM) {}

void LatentPathingCallback::ResumeLatent(bool abResult) const {
    if (spVM)
        spVM->ReturnFromLatent(uiStackID, BSScript::TypeTraits<bool>::CreateVarFromValue(abResult, *spVM));
}

bool LatentPathingCallback::Save(BSStorage &arkStorage) const {
    // there is one virtual machine, which is not saved
    BSTSmartPointer<BSScript::IVirtualMachine> pGlobalVM;
    QGlobalScriptVM(pGlobalVM);
    return spVM == pGlobalVM && arkStorage.Write(uiStackID) == BSStorageDefs::NONE;
}

bool LatentPathingCallback::Load(const BSStorage &akStorage) {
    QGlobalScriptVM(spVM);
    BSStorageDefs::ErrorCode eResult = akStorage.Read(uiStackID);
    return eResult == BSStorageDefs::NONE;
}

}}  // namespace GameScript::Internal

namespace GameScript {

PathingCallbackMgr::PathingCallbackMgr() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 105);
    if (BSPathEventManager::QInitialized())
        BSPathEventManager::QInstance().RegisterSink(this);
}

PathingCallbackMgr::~PathingCallbackMgr() {
    if (BSPathEventManager::QInitialized())
        BSPathEventManager::QInstance().UnregisterSink(this);
}

bool PathingCallbackMgr::AddLatent(unsigned int auiUniqueID, BSScript::IVirtualMachine *apVM, unsigned int auiStackID) {
    BSAutoLock<BSSpinLock> kLock(kLatentCallsLock);
    bool bRes = false;
    if (apVM) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 131);
        bRes = LatentCalls.SetAt(auiUniqueID, Internal::LatentPathingCallback(auiStackID, apVM));
    }
    return bRes;
}

bool PathingCallbackMgr::SaveGame(BSStorage &arkStorage) const {
    BSAutoLock<BSSpinLock> kLock(kLatentCallsLock);
    bool bRetVal = arkStorage.Write(LatentCalls.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SavePathingCallbackFunctor kFunctor(arkStorage);
        LatentCalls.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool PathingCallbackMgr::LoadGame(const BSStorage &akStorage) {
    BSAutoLock<BSSpinLock> kLock(kLatentCallsLock);
    unsigned int uiCount = 0;
    bool bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
    unsigned int uiID = 0;
    for (unsigned int uiCurCallback = 0; uiCurCallback < uiCount && bRetVal; ++uiCurCallback) {
        bRetVal = akStorage.Read(uiID) == BSStorageDefs::NONE;
        if (bRetVal) {
            Internal::LatentPathingCallback kCallback;
            bRetVal = kCallback.Load(akStorage);
            if (bRetVal)
                LatentCalls.SetAt(uiID, kCallback);
        }
    }
    return bRetVal;
}

void PathingCallbackMgr::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 181);
    BSAutoLock<BSSpinLock> kLock(kLatentCallsLock);
    LatentCalls.Clear(false);
}

BSEventNotifyControl PathingCallbackMgr::ProcessEvent(const BSPathEvent &akEvent, BSTEventSource<BSPathEvent> *) {
    BSAutoLock<BSSpinLock> kLock(kLatentCallsLock);
    Internal::LatentPathingCallback callback;
    if (LatentCalls.GetAt(akEvent.iEventId, callback)) {
        callback.ResumeLatent(akEvent.bResult);
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 200);
        LatentCalls.Remove(akEvent.iEventId);
    }
    return Continue;
}

}  // namespace GameScript
