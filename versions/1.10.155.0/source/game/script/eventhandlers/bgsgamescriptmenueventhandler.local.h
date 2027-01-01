#pragma once
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"

class BGSMessage;
class BSFixedString;
class BSStorage;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; }
namespace GameScript { namespace Internal { class EventRegistrationObjectList; }}

namespace GameScript {

namespace Internal {

class EventRegistrationObjectList : public BSIntrusiveRefCounted {
    EventRegistrationObjectList(const GameScript::Internal::EventRegistrationObjectList &);
public:
    EventRegistrationObjectList();
    void AddRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToRegister);
    void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister);
    void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObjToUnregister);
    bool QEmpty() const;
    void HandleEvent(BSScript::IVirtualMachine & aVM, const BSFixedString & arMenuName, const BGSMessage * abOpening);
    void HandleEvent(BSScript::IVirtualMachine & aVM, const BSFixedString & arMenuName, bool abOpening);
    bool Save(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const;
    static bool SaveEmpty(BSStorage & arStorage);
    bool Load(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, const BSStorage &, bool &);
    void DumpEventInformationToLog(const char * apLinePrefix, const char * apEventMessage, const char * apEventData, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::EventRegistrationObjectList & operator=(const GameScript::Internal::EventRegistrationObjectList &);
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> RegistrationSet;  // 0x8
};

}  // namespace Internal

}  // namespace GameScript
