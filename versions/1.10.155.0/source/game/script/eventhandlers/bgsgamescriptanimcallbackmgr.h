#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
struct BSAnimationGraphEvent;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class AnimCallbackMgr; }
namespace GameScript { namespace Internal { class AnimationCallbacks; class AnimationEventCallback; class CallbackList; class LatentAnimationCallback; }}

namespace GameScript {

namespace Internal {

class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    LatentAnimationCallback(unsigned int auiRemainingEvents, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    LatentAnimationCallback();
    void Send(bool abSuccess);
    bool Save(BSStorage & arkStorage) const;
    bool Load(const BSStorage & akStorage);
private:
    unsigned int uiRemainingEvents;  // 0x4
    unsigned int uiStackID;  // 0x8
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
};

class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    AnimationEventCallback(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj, unsigned int auiSenderFormID, const BSFixedString & asEventName);
    AnimationEventCallback(unsigned int auiSenderFormID, const BSFixedString & asEventName);
    void Send() const;
    void SendGraphDead() const;
    void GetTargetObj(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & arpObj);
    bool Save(const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSStorage & arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arValidObject);
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pTargetObj;  // 0x8
    unsigned int uiSenderFormID;  // 0x10
    BSFixedString sEventName;  // 0x18
};

class CallbackList : public BSIntrusiveRefCounted {
    CallbackList(const GameScript::Internal::CallbackList & auiSenderFormID);
public:
    CallbackList(unsigned int auiSenderFormID, const BSFixedString & asEventName);
    CallbackList(unsigned int auiSenderFormID);
    void AddLatent(const BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> & apCallback);
    void AddEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj);
    void RemoveEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj);
    void ReceivedEvent();
    void ReceivedGraphDead();
    bool QEmpty() const;
    const BSFixedString & QEventName() const;
    bool Save(const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSStorage & arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arDataValid);
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::CallbackList & operator=(const GameScript::Internal::CallbackList &);
    unsigned int uiSenderFormID;  // 0x4
    BSFixedString sEventName;  // 0x8
    BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLatentCallbacks;  // 0x10
    BSTHashMap<BSScript::Object *, BSTSmartPointer<GameScript::Internal::AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventCallbacks;  // 0x28
};

class AnimationCallbacks : public BSIntrusiveRefCounted, public BSTEventSink<BSAnimationGraphEvent> {
    AnimationCallbacks(const GameScript::Internal::AnimationCallbacks &);
public:
    AnimationCallbacks(unsigned int auiFormID, const BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> & aEventSourcesA);
    AnimationCallbacks();
    virtual ~AnimationCallbacks();
    unsigned int QFormID() const;
    bool QEmpty() const;
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    void AddLatent(const BSFixedString & asEventName, const BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> & apCallback);
    void AddEvent(const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj);
    void RemoveEvent(const BSFixedString & asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj);
    void RemoveAllEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspTargetObj);
    void ReceivedEvent(const BSFixedString & asName);
    bool Save(const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSStorage & arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arGraphUnloaded, bool & arDataValid);
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::AnimationCallbacks & operator=(const GameScript::Internal::AnimationCallbacks &);
    unsigned int uiFormID;  // 0xc
    BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kCallbackList;  // 0x10
};

}  // namespace Internal

class AnimCallbackMgr : public BSTSingletonSDM<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    struct AnimEvent {
        AnimEvent(const GameScript::AnimCallbackMgr::AnimEvent & arOther);
        AnimEvent(unsigned int auiFormID, const BSFixedString & asEventName);
        GameScript::AnimCallbackMgr::AnimEvent & operator=(const GameScript::AnimCallbackMgr::AnimEvent &);
        unsigned int uiFormID;  // 0x0
        BSFixedString sEventName;  // 0x8
    };
    AnimCallbackMgr();
    bool AddLatent(const BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator> & akEvent, BSScript::IVirtualMachine * apVM, unsigned int auiStackID);
    bool AddLatent(const GameScript::AnimCallbackMgr::AnimEvent & akEvent, BSScript::IVirtualMachine * apVM, unsigned int auiStackID);
    bool AddEvent(const GameScript::AnimCallbackMgr::AnimEvent & akEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj);
    void RemoveEvent(const GameScript::AnimCallbackMgr::AnimEvent & aEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspTargetObj);
    void RemoveAllEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apTargetObj);
    bool SaveGame(const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSStorage & arkStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arDataValid);
    void DropAllRunningData();
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    void ProcessAnimationEvent(const BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> & aspSender, const BSFixedString & aEvent);
    bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> & arpCallbackObj);
    BSSpinLock kWaitingObjectsLock;  // 0x4
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;  // 0x10
};

}  // namespace GameScript
