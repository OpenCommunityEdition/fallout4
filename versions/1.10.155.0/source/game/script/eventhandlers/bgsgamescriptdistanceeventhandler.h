#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; }
namespace GameScript { class DistanceEventHandler; }
namespace GameScript { namespace Internal { class DistanceEventData; }}

namespace GameScript {

class DistanceEventHandler : public BSTSingletonSDM<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~DistanceEventHandler();
private:
    DistanceEventHandler(const GameScript::DistanceEventHandler &);
public:
    DistanceEventHandler();
    void Update(unsigned int & aruiEventCount);
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, const BSStorage & aStorage, bool & arDataValid);
    void RegisterForDistanceLessThanEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, float afDistance);
    void RegisterForDistanceGreaterThanEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, float afDistance);
    void UnregisterForDistanceEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2);
    void UnregisterForAllDistanceEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    bool ValidDistanceObject(unsigned __int64 ahObj) const;
    void ForceReleaseObject(unsigned __int64 aObject);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void DumpDistanceInfoToLog() const;
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::DistanceEventHandler & operator=(const GameScript::DistanceEventHandler &);
    void RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, unsigned char aeType, float afDistance);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
    BSSpinLock DistanceLock;  // 0x18
    BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DistanceEventA;  // 0x20
};

}  // namespace GameScript
