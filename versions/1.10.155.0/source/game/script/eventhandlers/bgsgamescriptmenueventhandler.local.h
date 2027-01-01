#pragma once
#include "bscore/bstset.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bstsmartpointer.h"

class BGSMessage;
class BSFixedString;
class BSStorage;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
struct IHandleReaderWriter;
}

namespace GameScript {
namespace Internal {
class EventRegistrationObjectList;
}}

namespace GameScript {

namespace Internal {

class EventRegistrationObjectList : public BSIntrusiveRefCounted {
    EventRegistrationObjectList(const EventRegistrationObjectList &);
public:
    EventRegistrationObjectList() {}
    void AddRegistration(const BSTSmartPointer<BSScript::Object> &apObjToRegister);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object> &apObjToUnregister);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object> &apObjToUnregister) {
        RegistrationSet.RemoveElement(apObjToUnregister);
    }

    bool QEmpty() const { return RegistrationSet.QSize() == 0; }
    void HandleEvent(BSScript::IVirtualMachine &aVM, const BSFixedString &arMenuName, const BGSMessage *abOpening);
    void HandleEvent(BSScript::IVirtualMachine &aVM, const BSFixedString &arMenuName, bool abOpening);
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage &arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void DumpEventInformationToLog(const char *apLinePrefix, const char *apEventMessage, const char *apEventData, unsigned __int64 aObject,
                                   const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    EventRegistrationObjectList &operator=(const EventRegistrationObjectList &);
    BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> RegistrationSet;
};

}  // namespace Internal

}  // namespace GameScript
