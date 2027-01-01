#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class Variable; }
namespace GameScript { class CustomEventHandler; }
namespace GameScript { namespace Internal { class CustomEventRelay; }}

namespace GameScript {

class CustomEventHandler : public BSTSingletonSDM<GameScript::CustomEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~CustomEventHandler();
private:
    CustomEventHandler(const GameScript::CustomEventHandler &);
public:
    CustomEventHandler();
    void DropAllRunningData();
    void PreSave(BSScript::IVMSaveLoadInterface & arSaveLoadInterface) const;
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arDataValid);
    bool CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const BSFixedString & asEventName) const;
    void RegisterForCustomEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apEventSource, const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apEventTarget);
    void UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apEventSource, const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apEventTarget);
    void UnregisterForAllCustomEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apEventTarget);
    void SendCustomEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apEventSource, const BSFixedString & asEventName, const BSScrapArray<BSScript::Variable> & aArgsA) const;
    void DumpPersistenceInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, BSScript::ErrorLogger & arLogger) const;
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::CustomEventHandler & operator=(const GameScript::CustomEventHandler &);
    void DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
    BSSpinLock CustomEventLock;  // 0x18
    BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> CustomEventRelays;  // 0x20
};

}  // namespace GameScript
