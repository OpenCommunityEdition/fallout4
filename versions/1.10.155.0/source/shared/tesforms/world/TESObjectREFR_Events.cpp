#include <string.h>
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/hitdata.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

static REFREventCallbacks::IEventCallbackFactory *pHead = 0;

namespace REFREventCallbacks {

IEventCallback::~IEventCallback() {}

}  // namespace REFREventCallbacks

bool REFREventCallbacks::IEventCallback::LoadAndCreate(const BSStorage &akStorage,
    BSTSmartPointer<REFREventCallbacks::IEventCallback> &arpNewCallback) {
    arpNewCallback = 0;
    BSFixedString stype;
    bool bretVal = !akStorage.ReadString(stype, false);
    if (bretVal) {
        IEventCallbackFactory *pfactory = IEventCallbackFactory::GetFactory(stype.QString());
        bretVal = pfactory ? true : false;
        if (bretVal) {
            pfactory->Create(arpNewCallback);
            if (arpNewCallback.GetPtr())
                bretVal = arpNewCallback->Load(akStorage);
        }
    }
    return bretVal && arpNewCallback.GetPtr();
}

namespace REFREventCallbacks {

bool IEventCallback::Load(const BSStorage &arStorage) {
    return true;
}

IEventCallbackFactory::~IEventCallbackFactory() {}

}  // namespace REFREventCallbacks

REFREventCallbacks::IEventCallbackFactory *REFREventCallbacks::IEventCallbackFactory::GetFactory(const char *apType) {
    IEventCallbackFactory *pcurrFactory = 0;
    IEventCallbackFactory *presult = pHead;
    while (presult) {
        if (!BSstrnicmp(presult->GetCallbackType(), apType, 80)) {
            pcurrFactory = presult;
            break;
        }
        presult = presult->GetNext();
    }
    return pcurrFactory;
}

void REFREventCallbacks::IEventCallbackFactory::RegisterFactory(REFREventCallbacks::IEventCallbackFactory *apFactory) {
    for (IEventCallbackFactory *pcurrFactory = pHead; pcurrFactory; pcurrFactory = pcurrFactory->GetNext()) {
        if (!BSstrnicmp(pcurrFactory->GetCallbackType(), apFactory->GetCallbackType(), 80))
            return;
    }
    apFactory->SetNext(pHead);
    pHead = apFactory;
}

namespace {

template <class T>
BSTEventSource<T> &QSource() {
    static BSTEventSource<T> eventSource;
    return eventSource;
}

}  // namespace

namespace TESObjectREFR_Events {

void RegisterForEventProcessed(BSTEventSink<BGSEventProcessedEvent> *apSink) {
    QSource<BGSEventProcessedEvent>().RegisterSink(apSink);
}

void UnregisterForEventProcessed(BSTEventSink<BGSEventProcessedEvent> *apSink) {
    QSource<BGSEventProcessedEvent>().UnregisterSink(apSink);
}

void SendEventProcessed(unsigned int auiEventID, bool abStartedQuest) {
    QSource<BGSEventProcessedEvent>().Notify(BGSEventProcessedEvent(auiEventID, abStartedQuest));
}

void RegisterForTerminalMenuItemRun(BSTEventSink<TerminalMenuItemRunEvent> *apSink) {
    QSource<TerminalMenuItemRunEvent>().RegisterSink(apSink);
}

void UnregisterForTerminalMenuItemRun(BSTEventSink<TerminalMenuItemRunEvent> *apSink) {
    QSource<TerminalMenuItemRunEvent>().UnregisterSink(apSink);
}

void SendTerminalMenuItemRun(unsigned int auiTerminalFormID, unsigned short ausMenuItemID, TESObjectREFR &arTargetRef,
                             const BSTSmartPointer<REFREventCallbacks::IEventCallback> &arspCallback) {
    QSource<TerminalMenuItemRunEvent>().Notify(TerminalMenuItemRunEvent(auiTerminalFormID, ausMenuItemID, arTargetRef, arspCallback));
}

void RegisterForActivate(BSTEventSink<TESActivateEvent> *apSink) {
    QSource<TESActivateEvent>().RegisterSink(apSink);
}

void UnregisterForActivate(BSTEventSink<TESActivateEvent> *apSink) {
    QSource<TESActivateEvent>().UnregisterSink(apSink);
}

void SendActivate(const NiPointer<TESObjectREFR> &ahObjectActivated, const NiPointer<TESObjectREFR> &ahActionRef) {
    QSource<TESActivateEvent>().Notify(TESActivateEvent(ahObjectActivated, ahActionRef));
}

void RegisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent> *apSink) {
    QSource<TESExitFurnitureEvent>().RegisterSink(apSink);
}

void UnregisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent> *apSink) {
    QSource<TESExitFurnitureEvent>().UnregisterSink(apSink);
}

void SendExitFurniture(const NiPointer<TESObjectREFR> &aspFurnitureExited, const NiPointer<TESObjectREFR> &aspActionRef) {
    QSource<TESExitFurnitureEvent>().Notify(TESExitFurnitureEvent(aspFurnitureExited, aspActionRef));
}

void RegisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent> *apSink) {
    QSource<TESActiveEffectApplyRemoveEvent>().RegisterSink(apSink);
}

void UnregisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent> *apSink) {
    QSource<TESActiveEffectApplyRemoveEvent>().UnregisterSink(apSink);
}

void SendActiveEffectApplyRemoveEvent(const NiPointer<TESObjectREFR> &ahCaster, const NiPointer<TESObjectREFR> &ahTarget,
                                      unsigned short auiUniqueID, bool abIsApplied) {
    QSource<TESActiveEffectApplyRemoveEvent>().Notify(TESActiveEffectApplyRemoveEvent(ahCaster, ahTarget, auiUniqueID, abIsApplied));
}

void RegisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent> *apSink) {
    QSource<TESActorLocationChangeEvent>().RegisterSink(apSink);
}

void UnregisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent> *apSink) {
    QSource<TESActorLocationChangeEvent>().UnregisterSink(apSink);
}

void SendActorLocationChange(const NiPointer<TESObjectREFR> &ahRef, BGSLocation *apOldLoc, BGSLocation *apNewLoc) {
    QSource<TESActorLocationChangeEvent>().Notify(TESActorLocationChangeEvent(ahRef, apOldLoc, apNewLoc));
}

void RegisterForBookRead(BSTEventSink<TESBookReadEvent> *apSink) {
    QSource<TESBookReadEvent>().RegisterSink(apSink);
}

void UnregisterForBookRead(BSTEventSink<TESBookReadEvent> *apSink) {
    QSource<TESBookReadEvent>().UnregisterSink(apSink);
}

void SendBookRead(const NiPointer<TESObjectREFR> &ahRef, unsigned short ausUniqueID, unsigned int auiBaseID) {
    QSource<TESBookReadEvent>().Notify(TESBookReadEvent(ahRef, ausUniqueID, auiBaseID));
}

void UnregisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent> *apSink) {
    QSource<TESCellAttachDetachEvent>().UnregisterSink(apSink);
}

void SendCellAttachDetach(const NiPointer<TESObjectREFR> &ahObj, bool abAttached) {
    QSource<TESCellAttachDetachEvent>().Notify(TESCellAttachDetachEvent(ahObj, abAttached));
}

void UnregisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent> *apSink) {
    QSource<TESCellFullyLoadedEvent>().UnregisterSink(apSink);
}

void SendCellFullyLoaded(TESObjectCELL *apCell) {
    QSource<TESCellFullyLoadedEvent>().Notify(TESCellFullyLoadedEvent(apCell));
}

void UnregisterForCellReadyToApplyDecals(BSTEventSink<TESCellReadyToApplyDecalsEvent> *apSink) {
    QSource<TESCellReadyToApplyDecalsEvent>().UnregisterSink(apSink);
}

void SendCellReadyToApplyDecals(TESObjectCELL *apCell) {
    QSource<TESCellReadyToApplyDecalsEvent>().Notify(TESCellReadyToApplyDecalsEvent(apCell));
}

void RegisterForCombat(BSTEventSink<TESCombatEvent> *apSink) {
    QSource<TESCombatEvent>().RegisterSink(apSink);
}

void UnregisterForCombat(BSTEventSink<TESCombatEvent> *apSink) {
    QSource<TESCombatEvent>().UnregisterSink(apSink);
}

void SendCombat(const NiPointer<TESObjectREFR> &ahActor, const NiPointer<TESObjectREFR> &ahTarget, ACTOR_COMBAT_STATE aeNewState) {
    QSource<TESCombatEvent>().Notify(TESCombatEvent(ahActor, ahTarget, aeNewState));
}

void RegisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *apSink) {
    QSource<TESContainerChangedEvent>().RegisterSink(apSink);
}

void UnregisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *apSink) {
    QSource<TESContainerChangedEvent>().UnregisterSink(apSink);
}

void SendContainerChanged(unsigned int auiOldContainerFormID, unsigned int auiNewContainerFormID, unsigned int auiBaseObjFormID,
                          int aiItemCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) {
    QSource<TESContainerChangedEvent>().Notify(TESContainerChangedEvent(auiOldContainerFormID, auiNewContainerFormID, auiBaseObjFormID, aiItemCount, auiReferenceFormID, ausUniqueID));
}

void RegisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent> *apSink) {
    QSource<BGSLocationLoadedEvent>().RegisterSink(apSink);
}

void UnregisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent> *apSink) {
    QSource<BGSLocationLoadedEvent>().UnregisterSink(apSink);
}

void SendLocationLoaded(const BGSLocationLoadedEvent &arEvent) {
    QSource<BGSLocationLoadedEvent>().Notify(arEvent);
}

void RegisterForDeferredKill(BSTEventSink<TESDeferredKillEvent> *apSink) {
    QSource<TESDeferredKillEvent>().RegisterSink(apSink);
}

void UnregisterForDeferredKill(BSTEventSink<TESDeferredKillEvent> *apSink) {
    QSource<TESDeferredKillEvent>().UnregisterSink(apSink);
}

void SendDeferredKill(const NiPointer<TESObjectREFR> &arActorKilled, const NiPointer<TESObjectREFR> &arActorKiller) {
    QSource<TESDeferredKillEvent>().Notify(TESDeferredKillEvent(arActorKilled, arActorKiller));
}

void RegisterForDeath(BSTEventSink<TESDeathEvent> *apSink) {
    QSource<TESDeathEvent>().RegisterSink(apSink);
}

void UnregisterForDeath(BSTEventSink<TESDeathEvent> *apSink) {
    QSource<TESDeathEvent>().UnregisterSink(apSink);
}

void SendDeath(const NiPointer<TESObjectREFR> &ahActorDying, const NiPointer<TESObjectREFR> &ahActorKiller) {
    QSource<TESDeathEvent>().Notify(TESDeathEvent(ahActorDying, ahActorKiller, true));
}

void SendDying(const NiPointer<TESObjectREFR> &ahActorDying, const NiPointer<TESObjectREFR> &ahActorKiller) {
    QSource<TESDeathEvent>().Notify(TESDeathEvent(ahActorDying, ahActorKiller, false));
}

void RegisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent> *apSink) {
    QSource<TESDestructionStageChangedEvent>().RegisterSink(apSink);
}

void UnregisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent> *apSink) {
    QSource<TESDestructionStageChangedEvent>().UnregisterSink(apSink);
}

void SendDestructionStageChanged(const NiPointer<TESObjectREFR> &ahObject, unsigned int auiStartingStage, unsigned int auiEndingStage) {
    QSource<TESDestructionStageChangedEvent>().Notify(TESDestructionStageChangedEvent(ahObject, auiStartingStage, auiEndingStage));
}

void RegisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent> *apSink) {
    QSource<TESEnterBleedoutEvent>().RegisterSink(apSink);
}

void UnregisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent> *apSink) {
    QSource<TESEnterBleedoutEvent>().UnregisterSink(apSink);
}

void SendEnterBleedout(const NiPointer<TESObjectREFR> &ahSubject) {
    QSource<TESEnterBleedoutEvent>().Notify(TESEnterBleedoutEvent(ahSubject));
}

void RegisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent> *apSink) {
    QSource<TESEnterSneakingEvent>().RegisterSink(apSink);
}

void UnregisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent> *apSink) {
    QSource<TESEnterSneakingEvent>().UnregisterSink(apSink);
}

void SendEnterSneaking(const NiPointer<TESObjectREFR> &ahSubject) {
    QSource<TESEnterSneakingEvent>().Notify(TESEnterSneakingEvent(ahSubject));
}

void RegisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent> *apSink) {
    QSource<TESEscortWaitStartEvent>().RegisterSink(apSink);
}

void UnregisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent> *apSink) {
    QSource<TESEscortWaitStartEvent>().UnregisterSink(apSink);
}

void SendEscortWaitStart(const NiPointer<TESObjectREFR> &ahActor) {
    QSource<TESEscortWaitStartEvent>().Notify(TESEscortWaitStartEvent(ahActor));
}

void RegisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent> *apSink) {
    QSource<TESEscortWaitStopEvent>().RegisterSink(apSink);
}

void UnregisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent> *apSink) {
    QSource<TESEscortWaitStopEvent>().UnregisterSink(apSink);
}

void SendEscortWaitStop(const NiPointer<TESObjectREFR> &ahActor) {
    QSource<TESEscortWaitStopEvent>().Notify(TESEscortWaitStopEvent(ahActor));
}

void RegisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent> *apSink) {
    QSource<TESCommandModeCompleteCommandEvent>().RegisterSink(apSink);
}

void UnregisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent> *apSink) {
    QSource<TESCommandModeCompleteCommandEvent>().UnregisterSink(apSink);
}

void SendCommandModeCompleteCommand(const NiPointer<TESObjectREFR> &ahActor, const NiPointer<TESObjectREFR> &ahTarget, int aiCommandValue) {
    QSource<TESCommandModeCompleteCommandEvent>().Notify(TESCommandModeCompleteCommandEvent(ahActor, ahTarget, aiCommandValue));
}

void RegisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent> *apSink) {
    QSource<TESCommandModeEnterEvent>().RegisterSink(apSink);
}

void UnregisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent> *apSink) {
    QSource<TESCommandModeEnterEvent>().UnregisterSink(apSink);
}

void SendCommandModeEnter(const NiPointer<TESObjectREFR> &ahActor) {
    QSource<TESCommandModeEnterEvent>().Notify(TESCommandModeEnterEvent(ahActor));
}

void RegisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent> *apSink) {
    QSource<TESCommandModeExitEvent>().RegisterSink(apSink);
}

void UnregisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent> *apSink) {
    QSource<TESCommandModeExitEvent>().UnregisterSink(apSink);
}

void SendCommandModeExit(const NiPointer<TESObjectREFR> &ahActor) {
    QSource<TESCommandModeExitEvent>().Notify(TESCommandModeExitEvent(ahActor));
}

void RegisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent> *apSink) {
    QSource<TESCommandModeGiveCommandEvent>().RegisterSink(apSink);
}

void UnregisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent> *apSink) {
    QSource<TESCommandModeGiveCommandEvent>().UnregisterSink(apSink);
}

void SendCommandModeGiveCommand(const NiPointer<TESObjectREFR> &ahActor, const NiPointer<TESObjectREFR> &ahTarget, int aiCommandValue) {
    QSource<TESCommandModeGiveCommandEvent>().Notify(TESCommandModeGiveCommandEvent(ahActor, ahTarget, aiCommandValue));
}

void RegisterForEquip(BSTEventSink<TESEquipEvent> *apSink) {
    QSource<TESEquipEvent>().RegisterSink(apSink);
}

void UnregisterForEquip(BSTEventSink<TESEquipEvent> *apSink) {
    QSource<TESEquipEvent>().UnregisterSink(apSink);
}

void SendEquip(const NiPointer<TESObjectREFR> &ahActor, unsigned int auiBaseObjectFormID, unsigned short ausUniqueID,
               unsigned int auiOriginalRefrFormID, bool abEquipped) {
    QSource<TESEquipEvent>().Notify(TESEquipEvent(ahActor, auiBaseObjectFormID, ausUniqueID, auiOriginalRefrFormID, abEquipped));
}

void RegisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *apSink) {
    QSource<TESFormDeleteEvent>().RegisterSink(apSink);
}

void UnregisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *apSink) {
    QSource<TESFormDeleteEvent>().UnregisterSink(apSink);
}

void SendFormDeleteEvent(unsigned int auiFormID) {
    QSource<TESFormDeleteEvent>().Notify(TESFormDeleteEvent(auiFormID));
}

void RegisterForFormIDRemap(BSTEventSink<TESFormIDRemapEvent> *apSink) {
    QSource<TESFormIDRemapEvent>().RegisterSink(apSink);
}

void UnregisterForFormIDRemap(BSTEventSink<TESFormIDRemapEvent> *apSink) {
    QSource<TESFormIDRemapEvent>().UnregisterSink(apSink);
}

void SendFormIDRemapEvent(unsigned int auiOldID, unsigned int auiNewID) {
    QSource<TESFormIDRemapEvent>().Notify(TESFormIDRemapEvent(auiOldID, auiNewID));
}

void RegisterForFurniture(BSTEventSink<TESFurnitureEvent> *apSink) {
    QSource<TESFurnitureEvent>().RegisterSink(apSink);
}

void UnregisterForFurniture(BSTEventSink<TESFurnitureEvent> *apSink) {
    QSource<TESFurnitureEvent>().UnregisterSink(apSink);
}

void SendFurniture(const NiPointer<TESObjectREFR> &ahActor, const NiPointer<TESObjectREFR> &ahTarget,
                   TESFurnitureEvent::FurnitureEventType aeType) {
    QSource<TESFurnitureEvent>().Notify(TESFurnitureEvent(ahActor, ahTarget, aeType));
}

void RegisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent> *apSink) {
    QSource<TESGrabReleaseEvent>().RegisterSink(apSink);
}

void UnregisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent> *apSink) {
    QSource<TESGrabReleaseEvent>().UnregisterSink(apSink);
}

void SendGrabReleaseEvent(const NiPointer<TESObjectREFR> &apRef, bool abIsGrabbed) {
    QSource<TESGrabReleaseEvent>().Notify(TESGrabReleaseEvent(apRef, abIsGrabbed));
}

void RegisterForHit(BSTEventSink<TESHitEvent> *apSink) {
    QSource<TESHitEvent>().RegisterSink(apSink);
}

void UnregisterForHit(BSTEventSink<TESHitEvent> *apSink) {
    QSource<TESHitEvent>().UnregisterSink(apSink);
}

void SendHit(const NiPointer<TESObjectREFR> &ahTarget, const NiPointer<TESObjectREFR> &ahCause, unsigned int auiSourceFormID,
             unsigned int auiProjectileFormID, const BSFixedString &arMaterial) {
    QSource<TESHitEvent>().Notify(TESHitEvent(ahTarget, ahCause, auiSourceFormID, auiProjectileFormID, arMaterial));
}

void SendHit(const HitData &arHitData) {
    QSource<TESHitEvent>().Notify(TESHitEvent(arHitData));
}

void RegisterForHolotapeChatter(BSTEventSink<HolotapeChatterEvent> *apSink) {
    QSource<HolotapeChatterEvent>().RegisterSink(apSink);
}

void UnregisterForHolotapeChatter(BSTEventSink<HolotapeChatterEvent> *apSink) {
    QSource<HolotapeChatterEvent>().UnregisterSink(apSink);
}

void SendHolotapeChatter(const NiPointer<TESObjectREFR> &aspRef, const NiPointer<TESObjectREFR> &aspTapeRef, unsigned int auiTapeBaseID,
                         unsigned short ausTapeUniqueID, const char *apChatter, float afNumericData) {
    QSource<HolotapeChatterEvent>().Notify(HolotapeChatterEvent(aspRef, aspTapeRef, apChatter, afNumericData, auiTapeBaseID, ausTapeUniqueID));
}

void RegisterForHolotapePlay(BSTEventSink<HolotapePlayEvent> *apSink) {
    QSource<HolotapePlayEvent>().RegisterSink(apSink);
}

void UnregisterForHolotapePlay(BSTEventSink<HolotapePlayEvent> *apSink) {
    QSource<HolotapePlayEvent>().UnregisterSink(apSink);
}

void SendHolotapePlay(TESObjectREFR *apHolotapeOriginalRef, TESObjectREFR *apTerminal, unsigned int auiHolotapeBaseID,
                      unsigned short ausHolotapeRefID) {
    QSource<HolotapePlayEvent>().Notify(HolotapePlayEvent(apHolotapeOriginalRef, apTerminal, auiHolotapeBaseID, ausHolotapeRefID));
}

void RegisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent> *apSink) {
    QSource<WorkshopNPCTransferEvent>().RegisterSink(apSink);
}

void UnregisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent> *apSink) {
    QSource<WorkshopNPCTransferEvent>().UnregisterSink(apSink);
}

void SendWNPCTransferEvent(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &aspWNPCRef,
                           const BGSLocation *apLocation, const BGSKeyword *apActionKW) {
    QSource<WorkshopNPCTransferEvent>().Notify(WorkshopNPCTransferEvent(aspWNPCRef, apLocation, apActionKW));
}

void RegisterForInitScript(BSTEventSink<TESInitScriptEvent> *apSink) {
    QSource<TESInitScriptEvent>().RegisterSink(apSink);
}

void UnregisterForInitScript(BSTEventSink<TESInitScriptEvent> *apSink) {
    QSource<TESInitScriptEvent>().UnregisterSink(apSink);
}

void SendInitScript(const NiPointer<TESObjectREFR> &ahObjectInitialized) {
    QSource<TESInitScriptEvent>().Notify(TESInitScriptEvent(ahObjectInitialized));
}

void RegisterForLocationCleared(BSTEventSink<TESLocationClearedEvent> *apSink) {
    QSource<TESLocationClearedEvent>().RegisterSink(apSink);
}

void UnregisterForLocationCleared(BSTEventSink<TESLocationClearedEvent> *apSink) {
    QSource<TESLocationClearedEvent>().UnregisterSink(apSink);
}

void SendLocationClearedChange(const BGSLocation *apLocation) {
    QSource<TESLocationClearedEvent>().Notify(TESLocationClearedEvent(apLocation));
}

void RegisterForLockChanged(BSTEventSink<TESLockChangedEvent> *apSink) {
    QSource<TESLockChangedEvent>().RegisterSink(apSink);
}

void UnregisterForLockChanged(BSTEventSink<TESLockChangedEvent> *apSink) {
    QSource<TESLockChangedEvent>().UnregisterSink(apSink);
}

void SendLockChanged(const NiPointer<TESObjectREFR> &ahLockedObject) {
    QSource<TESLockChangedEvent>().Notify(TESLockChangedEvent(ahLockedObject));
}

void RegisterForLoadGame(BSTEventSink<TESLoadGameEvent> *apSink) {
    QSource<TESLoadGameEvent>().RegisterSink(apSink);
}

void UnregisterForLoadGame(BSTEventSink<TESLoadGameEvent> *apSink) {
    QSource<TESLoadGameEvent>().UnregisterSink(apSink);
}

void SendLoadGame() {
    QSource<TESLoadGameEvent>().Notify(TESLoadGameEvent());
}

void RegisterForMagicEffectApply(BSTEventSink<TESMagicEffectApplyEvent> *apSink) {
    QSource<TESMagicEffectApplyEvent>().RegisterSink(apSink);
}

void UnregisterForMagicEffectApply(BSTEventSink<TESMagicEffectApplyEvent> *apSink) {
    QSource<TESMagicEffectApplyEvent>().UnregisterSink(apSink);
}

void SendMagicEffectApply(const NiPointer<TESObjectREFR> &ahTarget, const NiPointer<TESObjectREFR> &ahCaster,
                          unsigned int auiMagicEffectFormID) {
    QSource<TESMagicEffectApplyEvent>().Notify(TESMagicEffectApplyEvent(ahTarget, ahCaster, auiMagicEffectFormID));
}

void RegisterForMagicWardHit(BSTEventSink<TESMagicWardHitEvent> *apSink) {
    QSource<TESMagicWardHitEvent>().RegisterSink(apSink);
}

void UnregisterForMagicWardHit(BSTEventSink<TESMagicWardHitEvent> *apSink) {
    QSource<TESMagicWardHitEvent>().UnregisterSink(apSink);
}

void SendMagicWardHit(const NiPointer<TESObjectREFR> &aspTarget, const NiPointer<TESObjectREFR> &aspCaster, unsigned int auiSpellFormID,
                      unsigned int auiStatus) {
    QSource<TESMagicWardHitEvent>().Notify(TESMagicWardHitEvent(aspTarget, aspCaster, auiSpellFormID, auiStatus));
}

void RegisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent> *apSink) {
    QSource<TESObjectLoadedEvent>().RegisterSink(apSink);
}

void UnregisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent> *apSink) {
    QSource<TESObjectLoadedEvent>().UnregisterSink(apSink);
}

void SendObjectLoaded(const unsigned int auiFormID, bool abLoaded) {
    QSource<TESObjectLoadedEvent>().Notify(TESObjectLoadedEvent(auiFormID, abLoaded));
}

void RegisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent> *apSink) {
    QSource<TESOpenCloseEvent>().RegisterSink(apSink);
}

void UnregisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent> *apSink) {
    QSource<TESOpenCloseEvent>().UnregisterSink(apSink);
}

void SendOpenCloseEvent(const NiPointer<TESObjectREFR> &apRef, const NiPointer<TESObjectREFR> &apActiveRef, bool abIsOpened) {
    QSource<TESOpenCloseEvent>().Notify(TESOpenCloseEvent(apRef, apActiveRef, abIsOpened));
}

void RegisterForPackage(BSTEventSink<TESPackageEvent> *apSink) {
    QSource<TESPackageEvent>().RegisterSink(apSink);
}

void UnregisterForPackage(BSTEventSink<TESPackageEvent> *apSink) {
    QSource<TESPackageEvent>().UnregisterSink(apSink);
}

void SendPackage(unsigned int auiPackageFormID, const NiPointer<TESObjectREFR> &ahActor, TESPackageEvent::PackageEventType aeType) {
    QSource<TESPackageEvent>().Notify(TESPackageEvent(auiPackageFormID, ahActor, aeType));
}

void RegisterForPerkEntryRun(BSTEventSink<TESPerkEntryRunEvent> *apSink) {
    QSource<TESPerkEntryRunEvent>().RegisterSink(apSink);
}

void UnregisterForPerkEntryRun(BSTEventSink<TESPerkEntryRunEvent> *apSink) {
    QSource<TESPerkEntryRunEvent>().UnregisterSink(apSink);
}

void SendPerkEntryRun(unsigned int auiPerkFormID, unsigned short ausPerkEntryID, const NiPointer<TESObjectREFR> &apTargetRef,
                      const NiPointer<TESObjectREFR> &apPerkOwner) {
    QSource<TESPerkEntryRunEvent>().Notify(TESPerkEntryRunEvent(auiPerkFormID, ausPerkEntryID, apTargetRef, apPerkOwner));
}

void RegisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent> *apSink) {
    QSource<TESPickpocketFailedEvent>().RegisterSink(apSink);
}

void UnregisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent> *apSink) {
    QSource<TESPickpocketFailedEvent>().UnregisterSink(apSink);
}

void SendPickpocketFailed(const NiPointer<TESObjectREFR> &aspVictimRef) {
    QSource<TESPickpocketFailedEvent>().Notify(TESPickpocketFailedEvent(aspVictimRef));
}

void RegisterForQuestInit(BSTEventSink<TESQuestInitEvent> *apSink) {
    QSource<TESQuestInitEvent>().RegisterSink(apSink);
}

void UnregisterForQuestInit(BSTEventSink<TESQuestInitEvent> *apSink) {
    QSource<TESQuestInitEvent>().UnregisterSink(apSink);
}

void SendQuestInit(unsigned int auiQuestFormID) {
    QSource<TESQuestInitEvent>().Notify(TESQuestInitEvent(auiQuestFormID));
}

void RegisterForQuestStage(BSTEventSink<TESQuestStageEvent> *apSink) {
    QSource<TESQuestStageEvent>().RegisterSink(apSink);
}

void UnregisterForQuestStage(BSTEventSink<TESQuestStageEvent> *apSink) {
    QSource<TESQuestStageEvent>().UnregisterSink(apSink);
}

void SendQuestStage(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID,
                    const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback) {
    QSource<TESQuestStageEvent>().Notify(TESQuestStageEvent(auiQuestFormID, ausStageID, aucItemID, apCallback));
}

void RegisterForQuestStageItemDone(BSTEventSink<TESQuestStageItemDoneEvent> *apSink) {
    QSource<TESQuestStageItemDoneEvent>().RegisterSink(apSink);
}

void UnregisterForQuestStageItemDone(BSTEventSink<TESQuestStageItemDoneEvent> *apSink) {
    QSource<TESQuestStageItemDoneEvent>().UnregisterSink(apSink);
}

void SendQuestStageItemDone(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID) {
    QSource<TESQuestStageItemDoneEvent>().Notify(TESQuestStageItemDoneEvent(auiQuestFormID, ausStageID, aucItemID));
}

void RegisterForQuestStartStop(BSTEventSink<TESQuestStartStopEvent> *apSink) {
    QSource<TESQuestStartStopEvent>().RegisterSink(apSink);
}

void UnregisterForQuestStartStop(BSTEventSink<TESQuestStartStopEvent> *apSink) {
    QSource<TESQuestStartStopEvent>().UnregisterSink(apSink);
}

void SendQuestStartStop(unsigned int auiQuestFormID, bool abQuestStarted, bool abQuestFailed) {
    QSource<TESQuestStartStopEvent>().Notify(TESQuestStartStopEvent(auiQuestFormID, abQuestStarted, abQuestFailed));
}

void RegisterForReset(BSTEventSink<TESResetEvent> *apSink) {
    QSource<TESResetEvent>().RegisterSink(apSink);
}

void UnregisterForReset(BSTEventSink<TESResetEvent> *apSink) {
    QSource<TESResetEvent>().UnregisterSink(apSink);
}

void SendReset(const NiPointer<TESObjectREFR> &ahObject) {
    QSource<TESResetEvent>().Notify(TESResetEvent(ahObject));
}

void RegisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *apSink) {
    QSource<TESResolveNPCTemplatesEvent>().RegisterSink(apSink);
}

void UnregisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *apSink) {
    QSource<TESResolveNPCTemplatesEvent>().UnregisterSink(apSink);
}

void SendResolveNPCTemplatesEvent(unsigned int auiNPCFormID) {
    QSource<TESResolveNPCTemplatesEvent>().Notify(TESResolveNPCTemplatesEvent(auiNPCFormID));
}

void RegisterForScene(BSTEventSink<TESSceneEvent> *apSink) {
    QSource<TESSceneEvent>().RegisterSink(apSink);
}

void UnregisterForScene(BSTEventSink<TESSceneEvent> *apSink) {
    QSource<TESSceneEvent>().UnregisterSink(apSink);
}

void SendScene(unsigned int auiSceneFormID, TESSceneEvent::SceneEventType aeType, unsigned short ausQuestStageID,
               const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback) {
    QSource<TESSceneEvent>().Notify(TESSceneEvent(auiSceneFormID, aeType, ausQuestStageID, apCallback));
}

void RegisterForSceneAction(BSTEventSink<TESSceneActionEvent> *apSink) {
    QSource<TESSceneActionEvent>().RegisterSink(apSink);
}

void UnregisterForSceneAction(BSTEventSink<TESSceneActionEvent> *apSink) {
    QSource<TESSceneActionEvent>().UnregisterSink(apSink);
}

void SendSceneAction(unsigned int auiSceneFormID, unsigned int auiActionID, unsigned int auiQuestFormID, unsigned int auiAliasID,
                     unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback) {
    QSource<TESSceneActionEvent>().Notify(TESSceneActionEvent(auiSceneFormID, auiActionID, auiQuestFormID, auiAliasID, ausQuestStageID, apCallback));
}

void RegisterForScenePhase(BSTEventSink<TESScenePhaseEvent> *apSink) {
    QSource<TESScenePhaseEvent>().RegisterSink(apSink);
}

void UnregisterForScenePhase(BSTEventSink<TESScenePhaseEvent> *apSink) {
    QSource<TESScenePhaseEvent>().UnregisterSink(apSink);
}

void SendScenePhase(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, TESScenePhaseEvent::ScenePhaseEventType aeType,
                    unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback) {
    QSource<TESScenePhaseEvent>().Notify(TESScenePhaseEvent(auiSceneFormID, auiPhaseIndex, aeType, ausQuestStageID, apCallback));
}

void RegisterForSellEvent(BSTEventSink<TESSellEvent> *apSink) {
    QSource<TESSellEvent>().RegisterSink(apSink);
}

void UnregisterForSellEvent(BSTEventSink<TESSellEvent> *apSink) {
    QSource<TESSellEvent>().UnregisterSink(apSink);
}

void SendSellEvent(const NiPointer<TESObjectREFR> &apSellerActor, unsigned int auiBuyerContainerID, unsigned short ausUniqueID) {
    QSource<TESSellEvent>().Notify(TESSellEvent(apSellerActor, auiBuyerContainerID, ausUniqueID));
}

void RegisterForSleepStartEvent(BSTEventSink<TESSleepStartEvent> *apSink) {
    QSource<TESSleepStartEvent>().RegisterSink(apSink);
}

void UnregisterForSleepStartEvent(BSTEventSink<TESSleepStartEvent> *apSink) {
    QSource<TESSleepStartEvent>().UnregisterSink(apSink);
}

void SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR> &aBed) {
    QSource<TESSleepStartEvent>().Notify(TESSleepStartEvent(afStartTime, afDesiredEndTime, aBed));
}

void RegisterForSleepStopEvent(BSTEventSink<TESSleepStopEvent> *apSink) {
    QSource<TESSleepStopEvent>().RegisterSink(apSink);
}

void UnregisterForSleepStopEvent(BSTEventSink<TESSleepStopEvent> *apSink) {
    QSource<TESSleepStopEvent>().UnregisterSink(apSink);
}

void SendSleepStopEvent(bool abInterrupted, const NiPointer<TESObjectREFR> &aBed) {
    QSource<TESSleepStopEvent>().Notify(TESSleepStopEvent(abInterrupted, aBed));
}

void RegisterForSpellCast(BSTEventSink<TESSpellCastEvent> *apSink) {
    QSource<TESSpellCastEvent>().RegisterSink(apSink);
}

void UnregisterForSpellCast(BSTEventSink<TESSpellCastEvent> *apSink) {
    QSource<TESSpellCastEvent>().UnregisterSink(apSink);
}

void SendSpellCast(const NiPointer<TESObjectREFR> &ahCaster, unsigned int auiSpellFormID) {
    QSource<TESSpellCastEvent>().Notify(TESSpellCastEvent(ahCaster, auiSpellFormID));
}

void RegisterForTopicInfo(BSTEventSink<TESTopicInfoEvent> *apSink) {
    QSource<TESTopicInfoEvent>().RegisterSink(apSink);
}

void UnregisterForTopicInfo(BSTEventSink<TESTopicInfoEvent> *apSink) {
    QSource<TESTopicInfoEvent>().UnregisterSink(apSink);
}

void SendTopicInfo(unsigned int auiTopicInfoFormID, const NiPointer<TESObjectREFR> &ahSpeaker,
                   TESTopicInfoEvent::TopicInfoEventType aeType, unsigned short ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback) {
    QSource<TESTopicInfoEvent>().Notify(TESTopicInfoEvent(auiTopicInfoFormID, ahSpeaker, aeType, ausStage, apCallback));
}

void RegisterForTrackedStatsEvent(BSTEventSink<TESTrackedStatsEvent> *apSink) {
    QSource<TESTrackedStatsEvent>().RegisterSink(apSink);
}

void UnregisterForTrackedStatsEvent(BSTEventSink<TESTrackedStatsEvent> *apSink) {
    QSource<TESTrackedStatsEvent>().UnregisterSink(apSink);
}

void SendTrackedStatsEvent(const BSFixedString &arStat, int aiValue) {
    QSource<TESTrackedStatsEvent>().Notify(TESTrackedStatsEvent(arStat, aiValue));
}

void RegisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent> *apSink) {
    QSource<TESObjectREFRTranslationEvent>().RegisterSink(apSink);
}

void UnregisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent> *apSink) {
    QSource<TESObjectREFRTranslationEvent>().UnregisterSink(apSink);
}

void SendTranslationEvent(const NiPointer<TESObjectREFR> &aspRef, TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE aeType) {
    QSource<TESObjectREFRTranslationEvent>().Notify(TESObjectREFRTranslationEvent(aspRef, aeType));
}

void RegisterForTrapHit(BSTEventSink<TESTrapHitEvent> *apSink) {
    QSource<TESTrapHitEvent>().RegisterSink(apSink);
}

void UnregisterForTrapHit(BSTEventSink<TESTrapHitEvent> *apSink) {
    QSource<TESTrapHitEvent>().UnregisterSink(apSink);
}

void SendTrapHit(TESTrapHitEvent::TrapHitEventType aeEventType, const NiPointer<TESObjectREFR> &ahTrap,
                 const NiPointer<TESObjectREFR> &ahActionRef, const hkVector4f &arTrapVelocity, const hkVector4f &arTrapLocation, unsigned int aeMaterial, bool abInitialHit, hknpMotionPropertiesId::Preset aeMotionType) {
    QSource<TESTrapHitEvent>().Notify(TESTrapHitEvent(aeEventType, ahTrap, ahActionRef, arTrapVelocity, arTrapLocation, aeMaterial, abInitialHit, aeMotionType));
}

void RegisterForTrigger(BSTEventSink<TESTriggerEvent> *apSink) {
    QSource<TESTriggerEvent>().RegisterSink(apSink);
}

void UnregisterForTrigger(BSTEventSink<TESTriggerEvent> *apSink) {
    QSource<TESTriggerEvent>().UnregisterSink(apSink);
}

void SendTrigger(const NiPointer<TESObjectREFR> &ahTrigger, const NiPointer<TESObjectREFR> &ahActionRef) {
    QSource<TESTriggerEvent>().Notify(TESTriggerEvent(ahTrigger, ahActionRef));
}

void RegisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent> *apSink) {
    QSource<TESTriggerEnterEvent>().RegisterSink(apSink);
}

void UnregisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent> *apSink) {
    QSource<TESTriggerEnterEvent>().UnregisterSink(apSink);
}

void SendTriggerEnter(const NiPointer<TESObjectREFR> &ahTrigger, const NiPointer<TESObjectREFR> &ahActionRef) {
    QSource<TESTriggerEnterEvent>().Notify(TESTriggerEnterEvent(ahTrigger, ahActionRef));
}

void RegisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent> *apSink) {
    QSource<TESTriggerLeaveEvent>().RegisterSink(apSink);
}

void UnregisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent> *apSink) {
    QSource<TESTriggerLeaveEvent>().UnregisterSink(apSink);
}

void SendTriggerLeave(const NiPointer<TESObjectREFR> &ahTrigger, const NiPointer<TESObjectREFR> &ahActionRef) {
    QSource<TESTriggerLeaveEvent>().Notify(TESTriggerLeaveEvent(ahTrigger, ahActionRef));
}

void RegisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *apSink) {
    QSource<TESUniqueIDChangeEvent>().RegisterSink(apSink);
}

void UnregisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *apSink) {
    QSource<TESUniqueIDChangeEvent>().UnregisterSink(apSink);
}

void SendUniqueIDChange(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID,
                        unsigned int auiNewBaseID, unsigned int auiObjectID) {
    QSource<TESUniqueIDChangeEvent>().Notify(TESUniqueIDChangeEvent(ausOldUniqueID, auiOldBaseID, ausNewUniqueID, auiNewBaseID, auiObjectID));
}

void RegisterForWaitStartEvent(BSTEventSink<TESWaitStartEvent> *apSink) {
    QSource<TESWaitStartEvent>().RegisterSink(apSink);
}

void UnregisterForWaitStartEvent(BSTEventSink<TESWaitStartEvent> *apSink) {
    QSource<TESWaitStartEvent>().UnregisterSink(apSink);
}

void SendWaitStartEvent(float afStartTime, float afDesiredEndTime) {
    QSource<TESWaitStartEvent>().Notify(TESWaitStartEvent(afStartTime, afDesiredEndTime));
}

void RegisterForWaitStopEvent(BSTEventSink<TESWaitStopEvent> *apSink) {
    QSource<TESWaitStopEvent>().RegisterSink(apSink);
}

void UnregisterForWaitStopEvent(BSTEventSink<TESWaitStopEvent> *apSink) {
    QSource<TESWaitStopEvent>().UnregisterSink(apSink);
}

void SendWaitStopEvent(bool abInterrupted) {
    QSource<TESWaitStopEvent>().Notify(TESWaitStopEvent(abInterrupted));
}

void RegisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent> *apSink) {
    QSource<TESSwitchRaceCompleteEvent>().RegisterSink(apSink);
}

void UnregisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent> *apSink) {
    QSource<TESSwitchRaceCompleteEvent>().UnregisterSink(apSink);
}

void SendSwitchRaceCompleteEvent(const NiPointer<TESObjectREFR> &ahSubject) {
    QSource<TESSwitchRaceCompleteEvent>().Notify(TESSwitchRaceCompleteEvent(ahSubject));
}

void RegisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent> *apSink) {
    QSource<TESConsciousnessEvent>().RegisterSink(apSink);
}

void UnregisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent> *apSink) {
    QSource<TESConsciousnessEvent>().UnregisterSink(apSink);
}

void SendConsciousnessEvent(bool abUnconscious, NiPointer<TESObjectREFR> aspActor) {
    QSource<TESConsciousnessEvent>().Notify(TESConsciousnessEvent(abUnconscious, aspActor));
}

void RegisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent> *apSink) {
    QSource<TESLimbCrippleEvent>().RegisterSink(apSink);
}

void UnregisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent> *apSink) {
    QSource<TESLimbCrippleEvent>().UnregisterSink(apSink);
}

void SendLimbCrippleEvent(const ActorValueInfo &arActorValue, bool abCrippled, NiPointer<TESObjectREFR> ahCrippledActor,
                          bool abSubsegment) {
    QSource<TESLimbCrippleEvent>().Notify(TESLimbCrippleEvent(arActorValue, abCrippled, ahCrippledActor, abSubsegment));
}

void RegisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *apSink) {
    QSource<TESPickNewIdleEvent>().RegisterSink(apSink);
}

void UnregisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *apSink) {
    QSource<TESPickNewIdleEvent>().UnregisterSink(apSink);
}

void SendPickNewIdleEvent(const NiPointer<TESObjectREFR> &aspActor) {
    QSource<TESPickNewIdleEvent>().Notify(TESPickNewIdleEvent(aspActor));
}

void RegisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent> *apSink) {
    QSource<TESOnPCDialogueTargetEvent>().RegisterSink(apSink);
}

void UnregisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent> *apSink) {
    QSource<TESOnPCDialogueTargetEvent>().UnregisterSink(apSink);
}

void SendActorForOnPCDialogueTarget(const NiPointer<TESObjectREFR> &ahRef) {
    QSource<TESOnPCDialogueTargetEvent>().Notify(TESOnPCDialogueTargetEvent(ahRef));
}

void RegisterForRadiationDamage(BSTEventSink<BGSRadiationDamageEvent> *apSink) {
    QSource<BGSRadiationDamageEvent>().RegisterSink(apSink);
}

void UnregisterForRadiationDamage(BSTEventSink<BGSRadiationDamageEvent> *apSink) {
    QSource<BGSRadiationDamageEvent>().UnregisterSink(apSink);
}

void SendRadiationDamage(const NiPointer<TESObjectREFR> &aspActor, bool abIngested) {
    QSource<BGSRadiationDamageEvent>().Notify(BGSRadiationDamageEvent(aspActor, abIngested));
}

void RegisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent> *apSink) {
    QSource<BGSOnPlayerHealTeammateEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent> *apSink) {
    QSource<BGSOnPlayerHealTeammateEvent>().UnregisterSink(apSink);
}

void SendOnPlayerHealTeammate(const NiPointer<TESObjectREFR> &ahRef) {
    QSource<BGSOnPlayerHealTeammateEvent>().Notify(BGSOnPlayerHealTeammateEvent(ahRef));
}

void RegisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss> *apSink) {
    QSource<BGSOnPlayerCompanionDismiss>().RegisterSink(apSink);
}

void UnregisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss> *apSink) {
    QSource<BGSOnPlayerCompanionDismiss>().UnregisterSink(apSink);
}

void SendOnPlayerCompanionDismiss(const NiPointer<TESObjectREFR> &ahRef) {
    QSource<BGSOnPlayerCompanionDismiss>().Notify(BGSOnPlayerCompanionDismiss(ahRef));
}

void RegisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances> *apSink) {
    QSource<BGSOnPlayerFallLongDistances>().RegisterSink(apSink);
}

void UnregisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances> *apSink) {
    QSource<BGSOnPlayerFallLongDistances>().UnregisterSink(apSink);
}

void SendOnPlayerFallLongDistance(float afDamage) {
    QSource<BGSOnPlayerFallLongDistances>().Notify(BGSOnPlayerFallLongDistances(afDamage));
}

void RegisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent> *apSink) {
    QSource<BGSOnPlayerModArmorWeaponEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent> *apSink) {
    QSource<BGSOnPlayerModArmorWeaponEvent>().UnregisterSink(apSink);
}

void SendOnPlayerModArmorWeapon(TESBoundObject *apObject, BGSMod::Attachment::Mod *apModObject) {
    QSource<BGSOnPlayerModArmorWeaponEvent>().Notify(BGSOnPlayerModArmorWeaponEvent(apObject, apModObject));
}

void RegisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent> *apSink) {
    QSource<BGSOnPlayerCreateRobotEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent> *apSink) {
    QSource<BGSOnPlayerCreateRobotEvent>().UnregisterSink(apSink);
}

void SendOnPlayerCreateRobot(const NiPointer<TESObjectREFR> &aspRobot) {
    QSource<BGSOnPlayerCreateRobotEvent>().Notify(BGSOnPlayerCreateRobotEvent(aspRobot));
}

void RegisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent> *apSink) {
    QSource<BGSOnPlayerModRobotEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent> *apSink) {
    QSource<BGSOnPlayerModRobotEvent>().UnregisterSink(apSink);
}

void SendOnPlayerModRobot(const NiPointer<TESObjectREFR> &aspRobot, BGSMod::Attachment::Mod *apModObject) {
    QSource<BGSOnPlayerModRobotEvent>().Notify(BGSOnPlayerModRobotEvent(aspRobot, apModObject));
}

void RegisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent> *apSink) {
    QSource<BGSOnPlayerFireWeaponEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent> *apSink) {
    QSource<BGSOnPlayerFireWeaponEvent>().UnregisterSink(apSink);
}

void SendOnPlayerFireWeapon(TESBoundObject *apObject) {
    QSource<BGSOnPlayerFireWeaponEvent>().Notify(BGSOnPlayerFireWeaponEvent(apObject));
}

void RegisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent> *apSink) {
    QSource<BGSOnPlayerSwimmingEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent> *apSink) {
    QSource<BGSOnPlayerSwimmingEvent>().UnregisterSink(apSink);
}

void SendOnPlayerSwimming() {
    QSource<BGSOnPlayerSwimmingEvent>().Notify(BGSOnPlayerSwimmingEvent());
}

void RegisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent> *apSink) {
    QSource<BGSOnPlayerEnterVertibirdEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent> *apSink) {
    QSource<BGSOnPlayerEnterVertibirdEvent>().UnregisterSink(apSink);
}

void SendOnPlayerEnterVertibird(const NiPointer<TESObjectREFR> &ahRef) {
    QSource<BGSOnPlayerEnterVertibirdEvent>().Notify(BGSOnPlayerEnterVertibirdEvent(ahRef));
}

void RegisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent> *apSink) {
    QSource<BGSOnPlayerUseWorkBenchEvent>().RegisterSink(apSink);
}

void UnregisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent> *apSink) {
    QSource<BGSOnPlayerUseWorkBenchEvent>().UnregisterSink(apSink);
}

void SendOnPlayerUseWorkBench(const NiPointer<TESObjectREFR> &ahRef) {
    QSource<BGSOnPlayerUseWorkBenchEvent>().Notify(BGSOnPlayerUseWorkBenchEvent(ahRef));
}

void RegisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable> *apSink) {
    QSource<BGSOnSpeechChallengeAvailable>().RegisterSink(apSink);
}

void UnregisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable> *apSink) {
    QSource<BGSOnSpeechChallengeAvailable>().UnregisterSink(apSink);
}

void SendOnSpeechChallengeAvailable(const NiPointer<TESObjectREFR> &ahRef) {
    QSource<BGSOnSpeechChallengeAvailable>().Notify(BGSOnSpeechChallengeAvailable(ahRef));
}

}  // namespace TESObjectREFR_Events
