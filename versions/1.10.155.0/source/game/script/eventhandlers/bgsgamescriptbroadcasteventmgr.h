#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscriptvariable.h"

class BSFixedString;
class BSStorage;
template <class T> class BSTThreadScrapFunction;

namespace BSScript {
class ErrorLogger;
class IStackCallbackFunctor;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
}

namespace GameScript {
namespace Internal {
class BroadcastEventManager;
}}

namespace GameScript {

namespace Internal {

class BroadcastEventManager {
    BroadcastEventManager(const BroadcastEventManager &);
public:
    BroadcastEventManager();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid,
                  const char *aEventType, const BSScript::IVirtualMachine &aVM);
    void Register(const BSTSmartPointer<BSScript::Object> &apObject);
    void Unregister(const BSTSmartPointer<BSScript::Object> &apObject);
    void Broadcast(BSScript::IVirtualMachine &arVM, const BSFixedString &aEventName,
                   const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArguments,
                   const BSTSmartPointer<BSScript::IStackCallbackFunctor> &aspCallback) const;
    void DumpEventInformationToLog(const char *apLinePrefix, const char *apEventName, unsigned __int64 aObject,
                                   const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    BroadcastEventManager &operator=(const BroadcastEventManager &);
    void RegisterImpl(const BSTSmartPointer<BSScript::Object> &apObject);
    void UnregisterImpl(const BSTSmartPointer<BSScript::Object> &apObject);
    mutable BSSpinLock EventLock;
    BSTArray<BSTSmartPointer<BSScript::Object>> WantsEvents;
};

}  // namespace Internal

}  // namespace GameScript
