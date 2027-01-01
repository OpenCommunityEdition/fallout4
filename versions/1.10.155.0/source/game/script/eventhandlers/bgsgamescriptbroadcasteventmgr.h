#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IStackCallbackFunctor; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { namespace Internal { class BroadcastEventManager; }}

namespace GameScript {

namespace Internal {

class BroadcastEventManager {
    BroadcastEventManager(const GameScript::Internal::BroadcastEventManager &);
public:
    BroadcastEventManager();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arDataValid, const char * aEventType, const BSScript::IVirtualMachine & aVM);
    void Register(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void Unregister(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void Broadcast(BSScript::IVirtualMachine & arVM, const BSFixedString & aEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArguments, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback) const;
    void DumpEventInformationToLog(const char * apLinePrefix, const char * apEventName, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::BroadcastEventManager & operator=(const GameScript::Internal::BroadcastEventManager &);
    void RegisterImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void UnregisterImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    BSSpinLock EventLock;  // 0x0
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> WantsEvents;  // 0x8
};

}  // namespace Internal

}  // namespace GameScript
