#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.local.h"
#include "shared/animation/animationsystemmanagerutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/globalfunc.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptAnimCallbackMgr.cpp"

namespace GameScript { namespace {

const BSFixedString sOnAnimationEventC("OnAnimationEvent");
const BSFixedString sOnAnimationEventUnregisteredC("OnAnimationEventUnregistered");

AnimationEventArguments::AnimationEventArguments(const TESObjectREFR *apSender, const BSFixedString &asEventName,
                                                 BSScript::IVirtualMachine &arVM)
    : pSender(apSender), sEventName(asEventName), rVM(arVM) {}

AnimationEventArguments::AnimationEventArguments(const AnimationEventArguments &akOther)
    : pSender(akOther.pSender), sEventName(akOther.sEventName), rVM(akOther.rVM) {}

bool AnimationEventArguments::operator()(BSScrapArray<BSScript::Variable> &arArgs) const {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 60);
    arArgs.SetSize(2);
    arArgs[0] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(pSender, rVM);
    arArgs[1] = BSScript::TypeTraits<BSFixedString>::CreateVarFromValue(sEventName, rVM);
    return true;
}

void GetEventSources(unsigned int auiFormID, BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> &arSourcesA) {
    arSourcesA.Clear(true);
    TESForm *pForm = TESForm::GetFormByNumericID(auiFormID);
    if (pForm && pForm->IsReference())
        AnimationSystemUtils::GetEventSourcePointersFromGraph(*static_cast<TESObjectREFR *>(pForm), arSourcesA);
}

BSContainer::ForEachResult SendEventFunctor(BSScript::Object const *, const BSTSmartPointer<Internal::AnimationEventCallback> &apCallback) {
    if (apCallback)
        apCallback->Send();
    return BSContainer::Continue;
}

BSContainer::ForEachResult GraphDeadFunctor(BSScript::Object const *, const BSTSmartPointer<Internal::AnimationEventCallback> &apCallback) {
    if (apCallback)
        apCallback->SendGraphDead();
    return BSContainer::Continue;
}

CleanupListFunctor::CleanupListFunctor(const BSTSmartPointer<BSScript::Object> &aspTargetObj) : spTargetObj(aspTargetObj) {}

BSContainer::ForEachResult CleanupListFunctor::operator()(const BSFixedString &, const BSTSmartPointer<Internal::CallbackList> &apList,
                                                          bool &arbRemove) const {
    apList->RemoveEvent(spTargetObj);
    arbRemove = apList->QEmpty();
    return BSContainer::Continue;
}

CleanupCallbacksFunctor::CleanupCallbacksFunctor(const BSTSmartPointer<BSScript::Object> &aspTargetObj) : spTargetObj(aspTargetObj) {}

// Keeps what it removes, as the callbacks may only be destroyed when the lock is released.
BSContainer::ForEachResult CleanupCallbacksFunctor::operator()(unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks> &apCallbacks,
                                                               bool &arbRemove) {
    apCallbacks->RemoveAllEvents(spTargetObj);
    if (apCallbacks->QEmpty()) {
        RemovedCallbacks.Add(apCallbacks);
        arbRemove = true;
    } else {
        arbRemove = false;
    }
    return BSContainer::Continue;
}

}}  // namespace GameScript

namespace GameScript { namespace Internal {

void LatentAnimationCallback::Send(bool abSuccess) {
    if (uiRemainingEvents > 0)
        --uiRemainingEvents;
    if (uiRemainingEvents == 0)
        pVM->ReturnFromLatent(uiStackID, BSScript::TypeTraits<bool>::CreateVarFromValue(abSuccess, *pVM));
}

bool LatentAnimationCallback::Save(BSStorage &arkStorage) const {
    BSTSmartPointer<BSScript::IVirtualMachine> pGlobalVM;
    QGlobalScriptVM(pGlobalVM);
    bool bRetVal = pVM == pGlobalVM && arkStorage.Write(uiRemainingEvents) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arkStorage.Write(uiStackID) == BSStorageDefs::NONE;
    return bRetVal;
}

bool LatentAnimationCallback::Load(const BSStorage &akStorage) {
    bool bRetVal = akStorage.Read(uiRemainingEvents) == BSStorageDefs::NONE;
    bRetVal = bRetVal && akStorage.Read(uiStackID) == BSStorageDefs::NONE;
    QGlobalScriptVM(pVM);
    return bRetVal;
}

void AnimationEventCallback::Send() const {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    TESForm *pForm = TESForm::GetFormByNumericID(uiSenderFormID);
    TESObjectREFR *pRefr = pForm ? pForm->IsReference() : 0;
    if (pRefr) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 292);
        pVM->DispatchMethodCall(pTargetObj, sOnAnimationEventC, AnimationEventArguments(pRefr, sEventName, *pVM));
    }
}

void AnimationEventCallback::SendGraphDead() const {
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    QGlobalScriptVM(pVM);
    TESForm *pForm = TESForm::GetFormByNumericID(uiSenderFormID);
    TESObjectREFR *pRefr = pForm ? pForm->IsReference() : 0;
    if (pRefr) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 308);
        pVM->DispatchMethodCall(pTargetObj, sOnAnimationEventUnregisteredC, AnimationEventArguments(pRefr, sEventName, *pVM));
    }
}

bool AnimationEventCallback::Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const {
    return arkStorage.Write(akSaveLoadInterface.GetSaveHandleForObject(pTargetObj.GetPtr())) == BSStorageDefs::NONE;
}

bool AnimationEventCallback::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arValidObject) {
    unsigned __int64 uiObj = 0;
    bool bRetVal = aStorage.Read(uiObj) == BSStorageDefs::NONE;
    if (bRetVal) {
        if (!aSaveLoadInterface.GetObjectBySaveHandle(uiObj, pTargetObj)) {
            arValidObject = false;
            char pErrorBuffer[1024];
            BSsprintf(pErrorBuffer, sizeof(pErrorBuffer), "Object with save ID 0x%016I64X is missing, discarding animation event registration",
                      uiObj);
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
            QGlobalScriptVM(spVM);
            spVM->PostErrorToLogger(pErrorBuffer, BSScript::ErrorLogger::ERR_ERROR);
        }
    }
    return bRetVal;
}

void AnimationEventCallback::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                       BSScript::ErrorLogger &arLogger) const {
    if (pTargetObj && pTargetObj->GetHandle() == aObject) {
        // without a name, all scripts of the object
        if (aScriptName.QEmpty() || BSScript::IsTypeOrParentType(aScriptName, *pTargetObj)) {
            arLogger.PostError(
                [apLinePrefix, this](BSFixedString &arMessage) {
                    char pObjName[1024];
                    pTargetObj->CastToString(pObjName, sizeof(pObjName), false);
                    const TESForm *pSource = TESForm::GetFormByNumericID(uiSenderFormID);

                    BSStaticStringT<1024> buffer;
                    buffer.SPrintF("%s%s is registered for animation event %s coming from %s (%08X)", apLinePrefix, pObjName,
                                   static_cast<const char *>(sEventName), pSource ? pSource->GetFormEditorID() : "<null form>",
                                   uiSenderFormID);
                    arMessage << buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
        }
    }
}

void CallbackList::ReceivedEvent() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 377);
    for (unsigned int uiCurLatent = 0; uiCurLatent < kLatentCallbacks.QSize(); ++uiCurLatent)
        kLatentCallbacks[uiCurLatent]->Send(true);
    kLatentCallbacks.Clear(true);

    // the others stay registered
    kEventCallbacks.ForEach(SendEventFunctor);
}

void CallbackList::ReceivedGraphDead() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 391);
    for (unsigned int uiCurLatent = 0; uiCurLatent < kLatentCallbacks.QSize(); ++uiCurLatent)
        kLatentCallbacks[uiCurLatent]->Send(false);
    kLatentCallbacks.Clear(true);
    kEventCallbacks.ForEach(GraphDeadFunctor);
    kEventCallbacks.Clear(false);
}

bool CallbackList::Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const {
    bool bRetVal = arkStorage.WriteString(sEventName, false) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arkStorage.Write(kLatentCallbacks.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SaveArrayFunctor<BSTSmartPointer<LatentAnimationCallback>> latentSaveFunctor(arkStorage);
        kLatentCallbacks.ForEach(latentSaveFunctor);
        bRetVal = latentSaveFunctor.QSuccess() && arkStorage.Write(kEventCallbacks.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            SaveMapFunctor<BSScript::Object *, BSTSmartPointer<AnimationEventCallback>> callbackSaveFunctor(akSaveLoadInterface, arkStorage);
            kEventCallbacks.ForEach(callbackSaveFunctor);
            bRetVal = callbackSaveFunctor.QSuccess();
        }
    }
    return bRetVal;
}

bool CallbackList::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid) {
    unsigned int uiCount = 0;
    bool bRetVal = aStorage.ReadString(sEventName, false) == BSStorageDefs::NONE;
    bRetVal = bRetVal && aStorage.Read(uiCount) == BSStorageDefs::NONE;
    BSTSmartPointer<LatentAnimationCallback> spLatentCallback;
    for (unsigned int uiCurCallback = 0; uiCurCallback < uiCount && bRetVal; ++uiCurCallback) {
        spLatentCallback = new LatentAnimationCallback;
        bRetVal = spLatentCallback->Load(aStorage);
        if (bRetVal)
            kLatentCallbacks.Add(spLatentCallback);
    }

    bRetVal = bRetVal && aStorage.Read(uiCount) == BSStorageDefs::NONE;
    BSTSmartPointer<AnimationEventCallback> spEventCallback;
    for (unsigned int uiCurCallback = 0; uiCurCallback < uiCount && bRetVal; ++uiCurCallback) {
        bool bValidObject = true;
        spEventCallback = new AnimationEventCallback(uiSenderFormID, sEventName);
        bRetVal = spEventCallback->Load(aSaveLoadInterface, aStorage, bValidObject);
        if (bRetVal && bValidObject) {
            BSTSmartPointer<BSScript::Object> pTargetObj;
            spEventCallback->GetTargetObj(pTargetObj);
            kEventCallbacks.SetAt(pTargetObj.GetPtr(), spEventCallback);
        }
        arDataValid = arDataValid && bValidObject;
    }
    return bRetVal;
}

void CallbackList::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                             BSScript::ErrorLogger &arLogger) const {
    kEventCallbacks.ForEach([apLinePrefix, aObject, &aScriptName, &arLogger](
                                const BSScript::Object *, const BSTSmartPointer<AnimationEventCallback> &aspCallback) -> BSContainer::ForEachResult {
        if (aspCallback)
            aspCallback->DumpEventInformationToLog(apLinePrefix, aObject, aScriptName, arLogger);
        return BSContainer::Continue;
    });
}

AnimationCallbacks::AnimationCallbacks(unsigned int auiFormID, const BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> &aEventSourcesA)
    : uiFormID(auiFormID) {
    aEventSourcesA.ForEach([this](BSTEventSource<BSAnimationGraphEvent> *apSource) -> BSContainer::ForEachResult {
        if (apSource)
            apSource->RegisterSink(this);
        return BSContainer::Continue;
    });
}

AnimationCallbacks::~AnimationCallbacks() {
    BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> SourcesA;
    GetEventSources(uiFormID, SourcesA);
    SourcesA.ForEach([this](BSTEventSource<BSAnimationGraphEvent> *apSource) -> BSContainer::ForEachResult {
        if (apSource)
            apSource->UnregisterSink(this);
        return BSContainer::Continue;
    });
}

BSEventNotifyControl AnimationCallbacks::ProcessEvent(const BSAnimationGraphEvent &akEvent, BSTEventSource<BSAnimationGraphEvent> *) {
    // the manager keeps this object until the event is handled
    AnimCallbackMgr::QInstance().ProcessAnimationEvent(this, akEvent.TagC);
    return Continue;
}

void AnimationCallbacks::AddLatent(const BSFixedString &asEventName, const BSTSmartPointer<LatentAnimationCallback> &apCallback) {
    BSTSmartPointer<CallbackList> kList;
    if (!kCallbackList.GetAt(asEventName, kList) || !kList) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 529);
        kList = new CallbackList(uiFormID, asEventName);
        kCallbackList.SetAt(asEventName, kList);
    }
    kList->AddLatent(apCallback);
}

void AnimationCallbacks::AddEvent(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apTargetObj) {
    BSTSmartPointer<CallbackList> kList;
    if (!kCallbackList.GetAt(asEventName, kList) || !kList) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 544);
        kList = new CallbackList(uiFormID, asEventName);
        kCallbackList.SetAt(asEventName, kList);
    }
    kList->AddEvent(apTargetObj);
}

void AnimationCallbacks::RemoveEvent(const BSFixedString &asEventName, const BSTSmartPointer<BSScript::Object> &apTargetObj) {
    BSTSmartPointer<CallbackList> kList;
    if (kCallbackList.GetAt(asEventName, kList) && kList) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 559);
        kList->RemoveEvent(apTargetObj);
        if (kList->QEmpty())
            kCallbackList.Remove(asEventName);
    }
}

void AnimationCallbacks::RemoveAllEvents(const BSTSmartPointer<BSScript::Object> &aspTargetObj) {
    kCallbackList.ConditionalRemove(CleanupListFunctor(aspTargetObj));
}

void AnimationCallbacks::ReceivedEvent(const BSFixedString &asName) {
    if (asName == FixedStrings::strGraphDeleting) {
        // nothing more can come from this graph
        auto kCurrItem = kCallbackList.Begin();
        BSTSmartPointer<CallbackList> kCurrList;
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 583);
        while (kCurrItem != kCallbackList.End()) {
            kCallbackList.GetValue(kCurrItem, kCurrList);
            if (kCurrList)
                kCurrList->ReceivedGraphDead();
            kCurrItem = kCallbackList.RemoveAt(kCurrItem);
        }
    } else {
        BSTSmartPointer<CallbackList> kList;
        if (kCallbackList.GetAt(asName, kList) && kList) {
            kList->ReceivedEvent();
            if (kList->QEmpty()) {
                AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 601);
                kCallbackList.Remove(asName);
            }
        }
    }
}

bool AnimationCallbacks::Save(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const {
    bool bRetVal = WriteFormIDToSave(arkStorage, uiFormID);
    bRetVal = bRetVal && arkStorage.Write(kCallbackList.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SaveMapFunctor<BSFixedString, BSTSmartPointer<CallbackList>> kFunctor(akSaveLoadInterface, arkStorage);
        kCallbackList.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool AnimationCallbacks::Load(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arGraphUnloaded,
                              bool &arDataValid) {
    bool bRetVal = ReadFormIDFromSave(aStorage, uiFormID);
    arGraphUnloaded = false;
    unsigned int uiCount = 0;
    bRetVal = bRetVal && aStorage.Read(uiCount) == BSStorageDefs::NONE;
    BSTSmartPointer<CallbackList> spCallbackList;
    for (unsigned int uiCurCallback = 0; uiCurCallback < uiCount && bRetVal; ++uiCurCallback) {
        spCallbackList = new CallbackList(uiFormID);
        bRetVal = spCallbackList->Load(aSaveLoadInterface, aStorage, arDataValid);
        if (bRetVal && !spCallbackList->QEmpty())
            kCallbackList.SetAt(spCallbackList->QEventName(), spCallbackList);
    }

    if (bRetVal) {
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> SourcesA;
        GetEventSources(uiFormID, SourcesA);
        bool bHasSources = false;
        SourcesA.ForEach([&bHasSources, this](BSTEventSource<BSAnimationGraphEvent> *apSource) -> BSContainer::ForEachResult {
            if (apSource) {
                bHasSources = true;
                apSource->RegisterSink(this);
            }
            return BSContainer::Continue;
        });
        if (!bHasSources)
            arGraphUnloaded = true;
    }
    return bRetVal;
}

void AnimationCallbacks::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                   BSScript::ErrorLogger &arLogger) const {
    kCallbackList.ForEach([apLinePrefix, aObject, &aScriptName, &arLogger](
                              const BSFixedString &, const BSTSmartPointer<CallbackList> &aspList) -> BSContainer::ForEachResult {
        if (aspList)
            aspList->DumpEventInformationToLog(apLinePrefix, aObject, aScriptName, arLogger);
        return BSContainer::Continue;
    });
}

}}  // namespace GameScript::Internal

namespace GameScript {

bool AnimCallbackMgr::AddLatent(const AnimEvent &akEvent, BSScript::IVirtualMachine *apVM, unsigned int auiStackID) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 701);
    BSTArray<AnimEvent> kEvents;
    kEvents.Add(akEvent);
    return AddLatent(kEvents, apVM, auiStackID);
}

bool AnimCallbackMgr::AddLatent(const BSTArray<AnimEvent> &akEvent, BSScript::IVirtualMachine *apVM, unsigned int auiStackID) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 714);
    BSTSmartPointer<Internal::AnimationCallbacks> kCallbacks;
    BSTSmartPointer<Internal::LatentAnimationCallback> kLatent(new Internal::LatentAnimationCallback(akEvent.QSize(), auiStackID, apVM));
    bool bRetVal = true;
    BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
    for (unsigned int uiCurEvent = 0; uiCurEvent < akEvent.QSize() && bRetVal; ++uiCurEvent) {
        bRetVal = GetOrCreateCallback(akEvent[uiCurEvent].uiFormID, kCallbacks) && kCallbacks;
        if (bRetVal)
            kCallbacks->AddLatent(akEvent[uiCurEvent].sEventName, kLatent);
    }
    return bRetVal;
}

bool AnimCallbackMgr::AddEvent(const AnimEvent &akEvent, const BSTSmartPointer<BSScript::Object> &apTargetObj) {
    bool bRetVal = false;
    if (apTargetObj) {
        BSTSmartPointer<Internal::AnimationCallbacks> kCallbacks;
        BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
        bRetVal = GetOrCreateCallback(akEvent.uiFormID, kCallbacks) && kCallbacks;
        if (bRetVal)
            kCallbacks->AddEvent(akEvent.sEventName, apTargetObj);
    }
    return bRetVal;
}

void AnimCallbackMgr::RemoveEvent(const AnimEvent &aEvent, const BSTSmartPointer<BSScript::Object> &aspTargetObj) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 752);
    BSTSmartPointer<Internal::AnimationCallbacks> spCallbacks;
    if (aspTargetObj) {
        BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
        if (kWaitingObjects.GetAt(aEvent.uiFormID, spCallbacks) && spCallbacks) {
            spCallbacks->RemoveEvent(aEvent.sEventName, aspTargetObj);
            if (spCallbacks->QEmpty())
                kWaitingObjects.Remove(aEvent.uiFormID);
        }
    }
}

void AnimCallbackMgr::RemoveAllEvents(const BSTSmartPointer<BSScript::Object> &apTargetObj) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 774);
    CleanupCallbacksFunctor functor(apTargetObj);
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
        kWaitingObjects.ConditionalRemove(functor);
    }
}

bool AnimCallbackMgr::SaveGame(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage) const {
    BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
    bool bRetVal = arkStorage.Write(kWaitingObjects.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SaveMapFunctor<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks>> kFunctor(akSaveLoadInterface, arkStorage);
        kWaitingObjects.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

void AnimCallbackMgr::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 841);
    BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32> ObjsToDestruct;
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
        kWaitingObjects.ForEach(
            [&ObjsToDestruct](unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks> &aspCallbacks) -> BSContainer::ForEachResult {
                ObjsToDestruct.Add(aspCallbacks);
                return BSContainer::Continue;
            });
        kWaitingObjects.Clear(false);
    }
}

void AnimCallbackMgr::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sAnimation Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
    kWaitingObjects.ForEach([&indentedPrefix, aObject, &aScriptName, &arLogger](
                                unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks> &aspCallbacks) -> BSContainer::ForEachResult {
        if (aspCallbacks)
            aspCallbacks->DumpEventInformationToLog(indentedPrefix.QString(), aObject, aScriptName, arLogger);
        return BSContainer::Continue;
    });
}

void AnimCallbackMgr::ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks> &aspSender, const BSFixedString &aEvent) {
    BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
    aspSender->ReceivedEvent(aEvent);
    if (aspSender->QEmpty()) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 898);
        kWaitingObjects.Remove(aspSender->QFormID());
    }
}

bool AnimCallbackMgr::GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks> &arpCallbackObj) {
    arpCallbackObj = 0;
    if (!kWaitingObjects.GetAt(auiFormID, arpCallbackObj) || !arpCallbackObj) {
        // only a loaded graph can send events
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> SourcesA;
        GetEventSources(auiFormID, SourcesA);
        bool bHasSources = false;
        SourcesA.ForEach([&bHasSources](BSTEventSource<BSAnimationGraphEvent> *apSource) -> BSContainer::ForEachResult {
            if (apSource)
                bHasSources = true;
            return bHasSources ? BSContainer::Stop : BSContainer::Continue;
        });
        if (bHasSources) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 925);
            arpCallbackObj = new Internal::AnimationCallbacks(auiFormID, SourcesA);
            kWaitingObjects.SetAt(auiFormID, arpCallbackObj);
        } else {
            arpCallbackObj = 0;
        }
    }
    return arpCallbackObj != 0;
}

}  // namespace GameScript
