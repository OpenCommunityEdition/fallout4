#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T> class BSScrapArray;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class Variable;
}

namespace GameScript {
namespace Internal {
class CustomEventRelay;
}}

namespace {

class CustomEventTargets : public BSIntrusiveRefCounted {
public:
    BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> TargetsSet;
};

}  // namespace

namespace GameScript {

namespace Internal {

class CustomEventRelay : public BSIntrusiveRefCounted {
    CustomEventRelay(const CustomEventRelay &);
public:
    CustomEventRelay();
    static void CustomEventToFunctionName(const BSFixedString &asEventName, BSFixedString &arsFunctionName);
    void AddRelay(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apDestObj);
    void RemoveRelay(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apDestObj);
    void RemoveAllRelays(const BSTSmartPointer<BSScript::Object> &apDestObj);
    bool QHasRelays() const;
    void RelayEvent(const BSTSmartPointer<BSScript::Object> &apEventSource, const BSFixedString &asEventName,
                    const BSScrapArray<BSScript::Variable> &aArgsA, BSScript::IVirtualMachine &arVM) const;
    void PreSave(BSScript::IVMSaveLoadInterface &arSaveLoadInterface) const;
    bool Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const;
    static bool SaveEmpty(BSStorage &arStorage);
    static bool Load(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSScript::IVirtualMachine &arVM,
                     bool &arbDataValid, BSTSmartPointer<CustomEventRelay> &arpNewRelay);
    void DumpReceiversToLog(const char *apLinePrefix, BSScript::ErrorLogger &arLogger) const;
    void DumpEventInformationToLog(const char *apLinePrefix, const BSTSmartPointer<BSScript::Object> &aspSender,
                                   const unsigned __int64 aTargetObj, const BSFixedString &aScriptName,
                                   BSScript::ErrorLogger &arLogger) const;
private:
    CustomEventRelay &operator=(const CustomEventRelay &);
    BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets>, BSTDefaultScatterTable> EventsMap;
};

}  // namespace Internal

}  // namespace GameScript
