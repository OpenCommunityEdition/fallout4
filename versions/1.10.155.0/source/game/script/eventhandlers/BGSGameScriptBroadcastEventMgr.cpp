#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/eventhandlers/bgsgamescriptbroadcasteventmgr.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptBroadcastEventMgr.cpp"

namespace GameScript { namespace Internal {

BroadcastEventManager::BroadcastEventManager() {}

void BroadcastEventManager::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 35);
    BSAutoLock<BSSpinLock> autoLock(EventLock);
    WantsEvents.Clear(true);
}

bool BroadcastEventManager::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
    BSAutoLock<BSSpinLock> autoLock(EventLock);

    bool bRetVal = arStorage.Write(WantsEvents.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        WantsEvents.ForEach([&bRetVal, &arStorage, &aSaveLoadInterface](
                                const BSTSmartPointer<BSScript::Object> &apObj) -> BSContainer::ForEachResult {
            bRetVal = arStorage.Write(aSaveLoadInterface.GetSaveHandleForObject(apObj.GetPtr())) == BSStorageDefs::NONE;
            return bRetVal ? BSContainer::Continue : BSContainer::Stop;
        });
    }
    return bRetVal;
}

void BroadcastEventManager::Register(const BSTSmartPointer<BSScript::Object> &apObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 112);
    BSAutoLock<BSSpinLock> autoLock(EventLock);
    RegisterImpl(apObject);
}

void BroadcastEventManager::Unregister(const BSTSmartPointer<BSScript::Object> &apObject) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 121);
    BSAutoLock<BSSpinLock> autoLock(EventLock);
    UnregisterImpl(apObject);
}

void BroadcastEventManager::Broadcast(BSScript::IVirtualMachine &arVM, const BSFixedString &aEventName,
                                      const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArguments,
                                      const BSTSmartPointer<BSScript::IStackCallbackFunctor> &aspCallback) const {
    BSScript::AutoMultiDispatchCallback autoCallback(aspCallback);
    BSAutoLock<BSSpinLock> autoLock(EventLock);

    WantsEvents.ForEach([&arVM, &aEventName, &aArguments, &aspCallback](
                            const BSTSmartPointer<BSScript::Object> &apObj) -> BSContainer::ForEachResult {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 140);
        arVM.DispatchMethodCall(apObj, aEventName, aArguments, aspCallback);
        return BSContainer::Continue;
    });
}

void BroadcastEventManager::DumpEventInformationToLog(const char *apLinePrefix, const char *apEventName, const unsigned __int64 aObject,
                                                      const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const {
    BSAutoLock<BSSpinLock> autoLock(EventLock);

    WantsEvents.ForEach([apLinePrefix, apEventName, aObject, &aScriptName,
                         &arLogger](const BSTSmartPointer<BSScript::Object> &aspEventTarget) -> BSContainer::ForEachResult {
        if (aspEventTarget && aspEventTarget->GetHandle() == aObject) {
            // without a name, all scripts of the object
            if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *aspEventTarget)) {
                arLogger.PostError(
                    [&aspEventTarget, apLinePrefix, apEventName](BSFixedString &arMessage) {
                        char pObjName[1024];
                        aspEventTarget->CastToString(pObjName, sizeof(pObjName), false);

                        BSStaticStringT<1024> buffer;
                        buffer.SPrintF("%s%s is registered for %s events", apLinePrefix, pObjName, apEventName);
                        arMessage << buffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_INFO);
            }
        }
        return BSContainer::Continue;
    });
}

void BroadcastEventManager::RegisterImpl(const BSTSmartPointer<BSScript::Object> &apObject) {
    if (Find(WantsEvents, apObject) == 0xFFFFFFFF)
        WantsEvents.Add(apObject);
}

void BroadcastEventManager::UnregisterImpl(const BSTSmartPointer<BSScript::Object> &apObject) {
    const unsigned int uiPosition = Find(WantsEvents, apObject);
    if (uiPosition != 0xFFFFFFFF)
        WantsEvents.RemoveFast(uiPosition);
}

}}  // namespace GameScript::Internal
