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
namespace GameScript { class LOSEventHandler; }
namespace GameScript { namespace Internal { class LOSEventData; }}

namespace GameScript {

class LOSEventHandler : public BSTSingletonSDM<GameScript::LOSEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~LOSEventHandler();
private:
    LOSEventHandler(const GameScript::LOSEventHandler &);
public:
    LOSEventHandler();
    void Update(unsigned int & aruiTotalLOSCount);
    void DropAllRunningData();
    void PreSave(BSScript::IVMSaveLoadInterface & arSaveLoadInterface) const;
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, unsigned short aLoadedVersion, const BSStorage & aStorage, bool & arDataValid);
    void RegisterForDetectGainLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 aViewer, unsigned __int64 aTarget);
    void RegisterForDetectLostLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 aViewer, unsigned __int64 aTarget);
    void RegisterForDirectGainLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 aViewer, const BSFixedString & asSourceNode, unsigned __int64 aTarget, const BSFixedString & asTargetNode);
    void RegisterForDirectLostLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 aViewer, const BSFixedString & asSourceNode, unsigned __int64 aTarget, const BSFixedString & asTargetNode);
    void UnregisterForLOSEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 aViewer, unsigned __int64 aTarget);
    void UnregisterForAllLOSEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void ForceReleaseObject(unsigned __int64 aObject);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void DumpLOSInfoToLog() const;
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::LOSEventHandler & operator=(const GameScript::LOSEventHandler &);
    void RegisterForDetectLOSEventsImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 aViewer, unsigned __int64 aTarget, unsigned char aeType);
    void RegisterForDirectLOSEventsImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, unsigned __int64 aViewer, const BSFixedString & asSourceNode, unsigned __int64 aTarget, const BSFixedString & asTargetNode, unsigned char aeType);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
    BSSpinLock LOSLock;  // 0x18
    BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> LOSEventA;  // 0x20
    unsigned int uiNextLOSEventToCheck;  // 0x38
};

}  // namespace GameScript
