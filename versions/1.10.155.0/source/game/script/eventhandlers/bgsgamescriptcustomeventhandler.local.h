#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class Variable; }
namespace GameScript { namespace Internal { class CustomEventRelay; }}

namespace `anonymous-namespace' {

class CustomEventTargets : public BSIntrusiveRefCounted {
public:
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> TargetsSet;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace GameScript {

namespace Internal {

class CustomEventRelay : public BSIntrusiveRefCounted {
    CustomEventRelay(const GameScript::Internal::CustomEventRelay &);
public:
    CustomEventRelay();
    static void CustomEventToFunctionName(const BSFixedString & asEventName, BSFixedString & arsFunctionName);
    void AddRelay(const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    void RemoveRelay(const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    void RemoveAllRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apDestObj);
    bool QHasRelays() const;
    void RelayEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apEventSource, const BSFixedString & asEventName, const BSScrapArray<BSScript::Variable> & aArgsA, BSScript::IVirtualMachine & arVM) const;
    void PreSave(BSScript::IVMSaveLoadInterface & arSaveLoadInterface) const;
    bool Save(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface) const;
    static bool SaveEmpty(BSStorage & arStorage);
    static bool Load(const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSScript::IVirtualMachine & arVM, bool & arbDataValid, BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount> & arpNewRelay);
    void DumpReceiversToLog(const char * apLinePrefix, BSScript::ErrorLogger & arLogger) const;
    void DumpEventInformationToLog(const char * apLinePrefix, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspSender, const unsigned __int64 aTargetObj, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::CustomEventRelay & operator=(const GameScript::Internal::CustomEventRelay &);
    BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> EventsMap;  // 0x8
};

}  // namespace Internal

}  // namespace GameScript
