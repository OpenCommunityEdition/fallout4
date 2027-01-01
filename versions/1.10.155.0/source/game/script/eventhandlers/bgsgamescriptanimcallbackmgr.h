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
struct BSAnimationGraphEvent;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
}

namespace GameScript {
class AnimCallbackMgr;
}

namespace GameScript {
namespace Internal {
class AnimationCallbacks;
class AnimationEventCallback;
class CallbackList;
class LatentAnimationCallback;
}}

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
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    AnimationEventCallback(const BSTSmartPointer<BSScript::Object> &apTargetObj, unsigned int auiSenderFormID,
                           const BSFixedString &asEventName)
        : pTargetObj(apTargetObj), uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    AnimationEventCallback(unsigned int auiSenderFormID,
                           const BSFixedString &asEventName) : uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    void Send() const;
    void SendGraphDead() const;
    void GetTargetObj(BSTSmartPointer<BSScript::Object> &arpObj) { arpObj = pTargetObj; }
    bool Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arValidObject);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                   BSScript::ErrorLogger &arLogger) const;
private:
    BSTSmartPointer<BSScript::Object> pTargetObj;
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
};

class CallbackList : public BSIntrusiveRefCounted {
    CallbackList(const CallbackList &auiSenderFormID);
public:
    CallbackList(unsigned int auiSenderFormID,
                 const BSFixedString &asEventName) : uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    CallbackList(unsigned int auiSenderFormID) : uiSenderFormID(auiSenderFormID) {}

    void AddLatent(const BSTSmartPointer<LatentAnimationCallback> &apCallback) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 95);
        kLatentCallbacks.Add(apCallback);
    }

    void AddEvent(const BSTSmartPointer<BSScript::Object> &apTargetObj) {
        BSTSmartPointer<AnimationEventCallback> pTemp;
        if (!kEventCallbacks.GetAt(apTargetObj.GetPtr(), pTemp)) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 106);
            kEventCallbacks.SetAt(apTargetObj.GetPtr(),
                                  BSTSmartPointer<AnimationEventCallback>(new AnimationEventCallback(apTargetObj, uiSenderFormID,
                                                                                              sEventName)));
        }
    }

    void RemoveEvent(const BSTSmartPointer<BSScript::Object> &apTargetObj) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 115);
        kEventCallbacks.Remove(apTargetObj.GetPtr());
    }

    void ReceivedEvent();
    void ReceivedGraphDead();
    bool QEmpty() const { return kLatentCallbacks.QEmpty() && kEventCallbacks.QSize() == 0; }
    const BSFixedString &QEventName() const { return sEventName; }
    bool Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                   BSScript::ErrorLogger &arLogger) const;
private:
    CallbackList &operator=(const CallbackList &);
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<BSTSmartPointer<LatentAnimationCallback>> kLatentCallbacks;
    BSTHashMap<BSScript::Object *, BSTSmartPointer<AnimationEventCallback>, BSTDefaultScatterTable> kEventCallbacks;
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
    void AddLatent(const BSFixedString &asEventName, const BSTSmartPointer<LatentAnimationCallback> &apCallback);
    void AddEvent(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apTargetObj);
    void RemoveEvent(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apTargetObj);
    void RemoveAllEvents(const BSTSmartPointer<BSScript::Object> &aspTargetObj);
    void ReceivedEvent(const BSFixedString &asName);
    bool Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arGraphUnloaded,
              bool &arDataValid);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                   BSScript::ErrorLogger &arLogger) const;
private:
    AnimationCallbacks &operator=(const AnimationCallbacks &);
    unsigned int uiFormID;
    BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable> kCallbackList;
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
    bool AddLatent(const BSTArray<AnimEvent> &akEvent, BSScript::IVirtualMachine *apVM, unsigned int auiStackID);
    bool AddLatent(const AnimEvent &akEvent, BSScript::IVirtualMachine *apVM, unsigned int auiStackID);
    bool AddEvent(const AnimEvent &akEvent, const BSTSmartPointer<BSScript::Object> &apTargetObj);
    void RemoveEvent(const AnimEvent &aEvent, const BSTSmartPointer<BSScript::Object> &aspTargetObj);
    void RemoveAllEvents(const BSTSmartPointer<BSScript::Object> &apTargetObj);
    bool SaveGame(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid);
    void DropAllRunningData();
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                   BSScript::ErrorLogger &arLogger) const;
private:
    void ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks> &aspSender, const BSFixedString &aEvent);
    bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks> &arpCallbackObj);
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks>, BSTDefaultScatterTable> kWaitingObjects;
};

}  // namespace GameScript
