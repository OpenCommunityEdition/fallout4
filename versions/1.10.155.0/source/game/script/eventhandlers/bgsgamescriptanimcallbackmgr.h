#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
struct BSAnimationGraphEvent;
template <class T, class U> class BSTArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class AnimCallbackMgr; }
namespace GameScript { namespace Internal { class AnimationCallbacks; class AnimationEventCallback; class CallbackList; class LatentAnimationCallback; }}

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\eventhandlers\\BGSGameScriptAnimCallbackMgr.h"

namespace GameScript {

namespace Internal {

class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    LatentAnimationCallback(unsigned int auiRemainingEvents, unsigned int auiStackID, BSScript::IVirtualMachine *apVM)
        : uiRemainingEvents(auiRemainingEvents), uiStackID(auiStackID), pVM(apVM) {}
    LatentAnimationCallback() : uiRemainingEvents(0), uiStackID(0) {}
    void Send(bool abSuccess);
    bool Save(BSStorage &arkStorage) const;
    bool Load(const BSStorage &akStorage);
private:
    unsigned int uiRemainingEvents;
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    AnimationEventCallback(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj, unsigned int auiSenderFormID, const BSFixedString &asEventName)
        : pTargetObj(apTargetObj), uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    AnimationEventCallback(unsigned int auiSenderFormID, const BSFixedString &asEventName) : uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    void Send() const;
    void SendGraphDead() const;
    void GetTargetObj(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &arpObj) { arpObj = pTargetObj; }
    bool Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arValidObject);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pTargetObj;
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
};

class CallbackList : public BSIntrusiveRefCounted {
    CallbackList(const CallbackList &auiSenderFormID);
public:
    CallbackList(unsigned int auiSenderFormID, const BSFixedString &asEventName) : uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    CallbackList(unsigned int auiSenderFormID) : uiSenderFormID(auiSenderFormID) {}
    void AddLatent(const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> &apCallback) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 95);
        kLatentCallbacks.Add(apCallback);
    }
    void AddEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj) {
        BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount> pTemp;
        if (!kEventCallbacks.GetAt(apTargetObj.GetPtr(), pTemp)) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 106);
            kEventCallbacks.SetAt(apTargetObj.GetPtr(), BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>(new AnimationEventCallback(apTargetObj, uiSenderFormID, sEventName)));
        }
    }
    void RemoveEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 115);
        kEventCallbacks.Remove(apTargetObj.GetPtr());
    }
    void ReceivedEvent();
    void ReceivedGraphDead();
    bool QEmpty() const { return kLatentCallbacks.QEmpty() && kEventCallbacks.QSize() == 0; }
    const BSFixedString &QEventName() const { return sEventName; }
    bool Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    CallbackList &operator=(const CallbackList &);
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLatentCallbacks;
    BSTHashMap<BSScript::Object *, BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventCallbacks;
};

class AnimationCallbacks : public BSIntrusiveRefCounted, public BSTEventSink<BSAnimationGraphEvent> {
    AnimationCallbacks(const AnimationCallbacks &);
public:
    AnimationCallbacks(unsigned int auiFormID, const BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> &aEventSourcesA);
    AnimationCallbacks() : uiFormID(0) {}
    virtual ~AnimationCallbacks();
    unsigned int QFormID() const { return uiFormID; }
    bool QEmpty() const { return kCallbackList.QSize() == 0; }
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    void AddLatent(const BSFixedString &asEventName, const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> &apCallback);
    void AddEvent(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj);
    void RemoveEvent(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj);
    void RemoveAllEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &aspTargetObj);
    void ReceivedEvent(const BSFixedString &asName);
    bool Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arGraphUnloaded, bool &arDataValid);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    AnimationCallbacks &operator=(const AnimationCallbacks &);
    unsigned int uiFormID;
    BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kCallbackList;
};

}  // namespace Internal

class AnimCallbackMgr : public BSTSingletonSDM<AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    struct AnimEvent {
        AnimEvent(const AnimEvent &arOther) : uiFormID(arOther.uiFormID), sEventName(arOther.sEventName) {}
        AnimEvent(unsigned int auiFormID, const BSFixedString &asEventName) : uiFormID(auiFormID), sEventName(asEventName) {}
        AnimEvent &operator=(const AnimEvent &);
        unsigned int uiFormID;
        BSFixedString sEventName;
    };
    AnimCallbackMgr() {  }
    bool AddLatent(const BSTArray<AnimEvent, BSTArrayHeapAllocator> &akEvent, BSScript::IVirtualMachine *apVM, unsigned int auiStackID);
    bool AddLatent(const AnimEvent &akEvent, BSScript::IVirtualMachine *apVM, unsigned int auiStackID);
    bool AddEvent(const AnimEvent &akEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj);
    void RemoveEvent(const AnimEvent &aEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &aspTargetObj);
    void RemoveAllEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apTargetObj);
    bool SaveGame(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid);
    void DropAllRunningData();
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    void ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> &aspSender, const BSFixedString &aEvent);
    bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> &arpCallbackObj);
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;
};

}  // namespace GameScript
