#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptvariable.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/misc/radiomanager.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptbasiceventhandler.h"
#include "shared/ai/actorvalue.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptBasicEventHandler.cpp"

namespace {

const BSFixedString sOnActivateEventC("OnActivate");
const BSFixedString sOnAliasInitEventC("OnAliasInit");
const BSFixedString sOnAliasResetEventC("OnAliasReset");
const BSFixedString sOnCellAttachEventC("OnCellAttach");
const BSFixedString sOnCellDetachEventC("OnCellDetach");
const BSFixedString sOnCellLoadEventC("OnCellLoad");
const BSFixedString sOnCloseEventC("OnClose");
const BSFixedString sOnCombatStateChangedEventC("OnCombatStateChanged");
const BSFixedString sOnCommandModeCompleteCommandEventC("OnCommandModeCompleteCommand");
const BSFixedString sOnCommandModeEnterEventC("OnCommandModeEnter");
const BSFixedString sOnCommandModeExitEventC("OnCommandModeExit");
const BSFixedString sOnCommandModeGiveCommandEventC("OnCommandModeGiveCommand");
const BSFixedString sOnConsciousnessStateChangedC("OnConsciousnessStateChanged");
const BSFixedString sOnCrippleEventC("OnCripple");
const BSFixedString sOnDeathEventC("OnDeath");
const BSFixedString sOnDeferredKill("OnDeferredKill");
const BSFixedString sOnDestructionStageChangedEventC("OnDestructionStageChanged");
const BSFixedString sOnDifficultyChangedEventC("OnDifficultyChanged");
const BSFixedString sOnDyingEventC("OnDying");
const BSFixedString sOnEffectStartEventNameC("OnEffectStart");
const BSFixedString sOnEffectFinishEventNameC("OnEffectFinish");
const BSFixedString sOnEnterBleedoutEventC("OnEnterBleedout");
const BSFixedString sOnEnterSneakingEventC("OnEnterSneaking");
const BSFixedString sOnEscortWaitStartEventC("OnEscortWaitStart");
const BSFixedString sOnEscortWaitStopEventC("OnEscortWaitStop");
const BSFixedString sOnExitFurnitureEventC("OnExitFurniture");
const BSFixedString sOnGetUpEventC("OnGetUp");
const BSFixedString sOnGrabEventC("OnGrab");
const BSFixedString sOnKillEventC("OnKill");
const BSFixedString sOnLoadEventC("OnLoad");
const BSFixedString sOnLocationChangeEventC("OnLocationChange");
const BSFixedString sOnLocationClearedEventC("OnLocationCleared");
const BSFixedString sOnLocationLoadedEventC("OnLocationLoaded");
const BSFixedString sOnLockStateChangedEventC("OnLockStateChanged");
const BSFixedString sOnOpenEventC("OnOpen");
const BSFixedString sOnPartialCrippleEventC("OnPartialCripple");
const BSFixedString PickPocketFailedEventC("OnPickpocketFailed");
const BSFixedString sOnPipboyRadioDetectionEventC("OnPipboyRadioDetection");
const BSFixedString sOnPlayerCreateRobotEventC("OnPlayerCreateRobot");
const BSFixedString sOnPlayerDialogueTargetEventC("OnPlayerDialogueTarget");
const BSFixedString sOnCompanionDismissEventC("OnCompanionDismiss");
const BSFixedString sOnPlayerEnterVertibirdEventC("OnPlayerEnterVertibird");
const BSFixedString sOnPlayerFallLongDistanceEventC("OnPlayerFallLongDistance");
const BSFixedString sOnPlayerFireWeaponEventC("OnPlayerFireWeapon");
const BSFixedString sOnPlayerHealTeammateEventC("OnPlayerHealTeammate");
const BSFixedString sOnPlayerLoadGameEventC("OnPlayerLoadGame");
const BSFixedString sOnPlayerModArmorWeaponEventC("OnPlayerModArmorWeapon");
const BSFixedString sOnPlayerModRobotEventC("OnPlayerModRobot");
const BSFixedString sOnPlayerSwimmingEventC("OnPlayerSwimming");
const BSFixedString sOnPlayerUseWorkBenchEventC("OnPlayerUseWorkBench");
const BSFixedString sOnPowerOffEventC("OnPowerOff");
const BSFixedString sOnPowerOnEventC("OnPowerOn");
const BSFixedString sOnQuestInitEventC("OnQuestInit");
const BSFixedString sOnRaceSwitchCompleteEventC("OnRaceSwitchComplete");
const BSFixedString sOnReadEventC("OnRead");
const BSFixedString sOnReleaseEventC("OnRelease");
const BSFixedString sOnResetEventC("OnReset");
const BSFixedString sOnSellEventC("OnSell");
const BSFixedString sOnSitEventC("OnSit");
const BSFixedString sOnSpeechChallengeAvailableC("OnSpeechChallengeAvailable");
const BSFixedString sOnSpellCastEventC("OnSpellCast");
const BSFixedString sOnTranslationAlmostCompleteEventC("OnTranslationAlmostComplete");
const BSFixedString sOnTranslationCompleteEventC("OnTranslationComplete");
const BSFixedString sOnTranslationFailedEventC("OnTranslationFailed");
const BSFixedString sOnTrapHitStartEventC("OnTrapHitStart");
const BSFixedString sOnTrapHitStopEventC("OnTrapHitStop");
const BSFixedString sOnTriggerEnterEventC("OnTriggerEnter");
const BSFixedString sOnTriggerLeaveEventC("OnTriggerLeave");
const BSFixedString sOnUnloadEventC("OnUnload");
const BSFixedString sOnWorkshopObjectDestroyedEventC("OnWorkshopObjectDestroyed");
const BSFixedString sOnWorkshopObjectMovedEventC("OnWorkshopObjectMoved");
const BSFixedString sOnWorkshopObjectPlacedEventC("OnWorkshopObjectPlaced");
const BSFixedString sOnWorkshopObjectRepairedEventC("OnWorkshopObjectRepaired");
const BSFixedString sOnWorkshopObjectGrabbedEventC("OnWorkshopObjectGrabbed");
const BSFixedString sOnWorkshopNPCTransferC("OnWorkshopNPCTransfer");
const BSFixedString sOnWorkshopModeEvent("OnWorkshopMode");

}  // namespace

namespace GameScript {

BasicEventHandler::BasicEventHandler(GameVM *apGameVM)
    : rGameVM(*apGameVM), rFragmentSystem(apGameVM->QFragmentSystem()), rHandlePolicy(apGameVM->QHandlePolicy()),
      rObjectBindPolicy(apGameVM->QObjectBindPolicy()) {
    QGlobalScriptVM(pVM);
}

BasicEventHandler::~BasicEventHandler() {}

void BasicEventHandler::RegisterForAllGameEvents() {
    RadioManager::RegisterPipboyTransmitterDetectionSink(this);
    PlayerDifficultySettingChanged::RegisterSink(this);
    TESObjectREFR_Events::RegisterForActivate(this);
    TESObjectREFR_Events::RegisterForActiveEffectApplyRemoveEvent(this);
    TESObjectREFR_Events::RegisterForActorLocationChange(this);
    TESObjectREFR_Events::RegisterForBookRead(this);
    TESObjectREFR_Events::RegisterForCellAttachDetach(this);
    TESObjectREFR_Events::RegisterForCellFullyLoaded(this);
    TESObjectREFR_Events::RegisterForCombat(this);
    TESObjectREFR_Events::RegisterForCommandModeCompleteCommand(this);
    TESObjectREFR_Events::RegisterForCommandModeEnter(this);
    TESObjectREFR_Events::RegisterForCommandModeExit(this);
    TESObjectREFR_Events::RegisterForCommandModeGiveCommand(this);
    TESObjectREFR_Events::RegisterForDeath(this);
    TESObjectREFR_Events::RegisterForDeferredKill(this);
    TESObjectREFR_Events::RegisterForDestructionStageChanged(this);
    TESObjectREFR_Events::RegisterForEnterBleedout(this);
    TESObjectREFR_Events::RegisterForEnterSneaking(this);
    TESObjectREFR_Events::RegisterForEscortWaitStart(this);
    TESObjectREFR_Events::RegisterForEscortWaitStop(this);
    TESObjectREFR_Events::RegisterForFurniture(this);
    TESObjectREFR_Events::RegisterForGrabReleaseEvent(this);
    TESObjectREFR_Events::RegisterForConsciousnessEvent(this);
    TESObjectREFR_Events::RegisterForLimbCrippleEvent(this);
    TESObjectREFR_Events::RegisterForLoadGame(this);
    TESObjectREFR_Events::RegisterForLocationCleared(this);
    TESObjectREFR_Events::RegisterForLocationLoaded(this);
    TESObjectREFR_Events::RegisterForLockChanged(this);
    TESObjectREFR_Events::RegisterForObjectLoaded(this);
    TESObjectREFR_Events::RegisterForOnPCDialogueTarget(this);
    TESObjectREFR_Events::RegisterForOnPlayerCompanionDismiss(this);
    TESObjectREFR_Events::RegisterForOnPlayerCreateRobot(this);
    TESObjectREFR_Events::RegisterForOnPlayerEnterVertibird(this);
    TESObjectREFR_Events::RegisterForOnPlayerFallLongDistance(this);
    TESObjectREFR_Events::RegisterForOnPlayerFireWeapon(this);
    TESObjectREFR_Events::RegisterForOnPlayerHealTeammate(this);
    TESObjectREFR_Events::RegisterForOnPlayerModArmorWeapon(this);
    TESObjectREFR_Events::RegisterForOnPlayerModRobot(this);
    TESObjectREFR_Events::RegisterForOnPlayerSwimming(this);
    TESObjectREFR_Events::RegisterForOnPlayerUseWorkBench(this);
    TESObjectREFR_Events::RegisterForOnSpeechChallengeAvailable(this);
    TESObjectREFR_Events::RegisterForOpenCloseEvent(this);
    TESObjectREFR_Events::RegisterForPickpocketFailed(this);
    TESObjectREFR_Events::RegisterForQuestInit(this);
    TESObjectREFR_Events::RegisterForReset(this);
    TESObjectREFR_Events::RegisterForSellEvent(this);
    TESObjectREFR_Events::RegisterForSpellCast(this);
    TESObjectREFR_Events::RegisterForSwitchRaceCompleteEvent(this);
    TESObjectREFR_Events::RegisterForTranslationEvent(this);
    TESObjectREFR_Events::RegisterForTrapHit(this);
    TESObjectREFR_Events::RegisterForTriggerEnter(this);
    TESObjectREFR_Events::RegisterForTriggerLeave(this);
    Workshop::RegisterForItemDestroyed(this);
    Workshop::RegisterForItemMoved(this);
    Workshop::RegisterForItemPlaced(this);
    Workshop::RegisterForItemRepaired(this);
    Workshop::RegisterForItemGrabbed(this);
    Workshop::RegisterForPowerOff(this);
    Workshop::RegisterForPowerOn(this);
    Workshop::RegisterForWorkshopModeEvent(this);
    TESObjectREFR_Events::RegisterForWNPCTransfer(this);
    TESObjectREFR_Events::RegisterForExitFurniture(this);
}

void BasicEventHandler::UnregisterForAllGameEvents() {
    RadioManager::UnregisterPipboyTransmitterDetectionSink(this);
    PlayerDifficultySettingChanged::UnregisterSink(this);
    TESObjectREFR_Events::UnregisterForActivate(this);
    TESObjectREFR_Events::UnregisterForActiveEffectApplyRemoveEvent(this);
    TESObjectREFR_Events::UnregisterForActorLocationChange(this);
    TESObjectREFR_Events::UnregisterForBookRead(this);
    TESObjectREFR_Events::UnregisterForCellAttachDetach(this);
    TESObjectREFR_Events::UnregisterForCellFullyLoaded(this);
    TESObjectREFR_Events::UnregisterForCombat(this);
    TESObjectREFR_Events::UnregisterForCommandModeCompleteCommand(this);
    TESObjectREFR_Events::UnregisterForCommandModeEnter(this);
    TESObjectREFR_Events::UnregisterForCommandModeExit(this);
    TESObjectREFR_Events::UnregisterForCommandModeGiveCommand(this);
    TESObjectREFR_Events::UnregisterForDeath(this);
    TESObjectREFR_Events::UnregisterForDeferredKill(this);
    TESObjectREFR_Events::UnregisterForDestructionStageChanged(this);
    TESObjectREFR_Events::UnregisterForEnterBleedout(this);
    TESObjectREFR_Events::UnregisterForEnterSneaking(this);
    TESObjectREFR_Events::UnregisterForEscortWaitStart(this);
    TESObjectREFR_Events::UnregisterForEscortWaitStop(this);
    TESObjectREFR_Events::UnregisterForFurniture(this);
    TESObjectREFR_Events::UnregisterForGrabReleaseEvent(this);
    TESObjectREFR_Events::UnregisterForConsciousnessEvent(this);
    TESObjectREFR_Events::UnregisterForLimbCrippleEvent(this);
    TESObjectREFR_Events::UnregisterForLoadGame(this);
    TESObjectREFR_Events::UnregisterForLocationCleared(this);
    TESObjectREFR_Events::UnregisterForLocationLoaded(this);
    TESObjectREFR_Events::UnregisterForLockChanged(this);
    TESObjectREFR_Events::UnregisterForObjectLoaded(this);
    TESObjectREFR_Events::UnregisterForOnPCDialogueTarget(this);
    TESObjectREFR_Events::UnregisterForOnPlayerCompanionDismiss(this);
    TESObjectREFR_Events::UnregisterForOnPlayerCreateRobot(this);
    TESObjectREFR_Events::UnregisterForOnPlayerEnterVertibird(this);
    TESObjectREFR_Events::UnregisterForOnPlayerFallLongDistance(this);
    TESObjectREFR_Events::UnregisterForOnPlayerFireWeapon(this);
    TESObjectREFR_Events::UnregisterForOnPlayerHealTeammate(this);
    TESObjectREFR_Events::UnregisterForOnPlayerModArmorWeapon(this);
    TESObjectREFR_Events::UnregisterForOnPlayerModRobot(this);
    TESObjectREFR_Events::UnregisterForOnPlayerSwimming(this);
    TESObjectREFR_Events::UnregisterForOnPlayerUseWorkBench(this);
    TESObjectREFR_Events::UnregisterForOnSpeechChallengeAvailable(this);
    TESObjectREFR_Events::UnregisterForOpenCloseEvent(this);
    TESObjectREFR_Events::UnregisterForPickpocketFailed(this);
    TESObjectREFR_Events::UnregisterForQuestInit(this);
    TESObjectREFR_Events::UnregisterForReset(this);
    TESObjectREFR_Events::UnregisterForSellEvent(this);
    TESObjectREFR_Events::UnregisterForSpellCast(this);
    TESObjectREFR_Events::UnregisterForSwitchRaceCompleteEvent(this);
    TESObjectREFR_Events::UnregisterForTranslationEvent(this);
    TESObjectREFR_Events::UnregisterForTrapHit(this);
    TESObjectREFR_Events::UnregisterForTriggerEnter(this);
    TESObjectREFR_Events::UnregisterForTriggerLeave(this);
    Workshop::UnregisterForItemDestroyed(this);
    Workshop::UnregisterForItemMoved(this);
    Workshop::UnregisterForItemPlaced(this);
    Workshop::UnregisterForItemRepaired(this);
    Workshop::UnregisterForItemGrabbed(this);
    Workshop::UnregisterForPowerOff(this);
    Workshop::UnregisterForPowerOn(this);
    Workshop::UnregisterForWorkshopModeEvent(this);
    TESObjectREFR_Events::UnregisterForWNPCTransfer(this);
    TESObjectREFR_Events::UnregisterForExitFurniture(this);
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSLocationLoadedEvent &arEvt, BSTEventSource<BGSLocationLoadedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 272);
    const unsigned __int64 hLocationHandle = rHandlePolicy.GetHandleForObject(arEvt.pLocation->GetFormType(), arEvt.pLocation);
    rGameVM.SendEventToObjectAndRelated(hLocationHandle, sOnLocationLoadedEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerCompanionDismiss &arEvt,
                                                     BSTEventSource<BGSOnPlayerCompanionDismiss> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 284);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hRef->GetFormType(), arEvt.hRef);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnCompanionDismissEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerCreateRobotEvent &arEvt,
                                                     BSTEventSource<BGSOnPlayerCreateRobotEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 296);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnPlayerCreateRobotEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 300);
            arArgs.SetSize(1);

            if (arEvt.spRobot && arEvt.spRobot->IsActor())
                arArgs[0] = BSScript::TypeTraits<Actor *>::CreateVarFromValue(arEvt.spRobot->IsActor(), *pVM);
            else
                arArgs[0] = BSScript::Variable::QNoneValue();
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerEnterVertibirdEvent &arEvt,
                                                     BSTEventSource<BGSOnPlayerEnterVertibirdEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 324);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPlayerEnterVertibirdEventC,
                                        SingleObjectRefrHandleArgument(arEvt.hRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerFallLongDistances &arEvt,
                                                     BSTEventSource<BGSOnPlayerFallLongDistances> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 337);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnPlayerFallLongDistanceEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 341);
            arArgs.SetSize(1);

            arArgs[0] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.fDamage, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerFireWeaponEvent &arEvt,
                                                     BSTEventSource<BGSOnPlayerFireWeaponEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 356);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnPlayerFireWeaponEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 360);
            arArgs.SetSize(1);

            arArgs[0] = BSScript::TypeTraits<TESForm *>::CreateVarFromValue(arEvt.pObject, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerHealTeammateEvent &arEvt,
                                                     BSTEventSource<BGSOnPlayerHealTeammateEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 376);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPlayerHealTeammateEventC, SingleActorArgument(arEvt.hRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerModArmorWeaponEvent &arEvt,
                                                     BSTEventSource<BGSOnPlayerModArmorWeaponEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 388);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnPlayerModArmorWeaponEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 392);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<TESForm *>::CreateVarFromValue(arEvt.pObject, *pVM);
            arArgs[1] = BSScript::TypeTraits<BGSMod::Attachment::Mod *>::CreateVarFromValue(arEvt.pModObject, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerModRobotEvent &arEvt, BSTEventSource<BGSOnPlayerModRobotEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 410);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnPlayerModRobotEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 414);
            arArgs.SetSize(2);

            if (arEvt.spRobot && arEvt.spRobot->IsActor())
                arArgs[0] = BSScript::TypeTraits<Actor *>::CreateVarFromValue(arEvt.spRobot->IsActor(), *pVM);
            else
                arArgs[0] = BSScript::Variable::QNoneValue();
            arArgs[1] = BSScript::TypeTraits<BGSMod::Attachment::Mod *>::CreateVarFromValue(arEvt.pModObject, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerSwimmingEvent &, BSTEventSource<BGSOnPlayerSwimmingEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 440);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPlayerSwimmingEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnPlayerUseWorkBenchEvent &arEvt,
                                                     BSTEventSource<BGSOnPlayerUseWorkBenchEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 452);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPlayerUseWorkBenchEventC, SingleObjectRefrHandleArgument(arEvt.hRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const BGSOnSpeechChallengeAvailable &arEvt,
                                                     BSTEventSource<BGSOnSpeechChallengeAvailable> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 464);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnSpeechChallengeAvailableC,
                                        SingleObjectRefrHandleArgument(arEvt.hRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const RadioManager::PipboyTransmitterDetectionEvent &arEvt,
                                                     BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 476);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.rTransmitter.GetFormType(), &arEvt.rTransmitter);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPipboyRadioDetectionEventC,
                                        SingleSimpleArgument<bool>(arEvt.Detected, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESActivateEvent &arEvt, BSTEventSource<TESActivateEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 488);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hObjectActivated->GetFormType(), arEvt.hObjectActivated);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnActivateEventC, SingleObjectRefrHandleArgument(arEvt.hActionRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESExitFurnitureEvent &arEvt, BSTEventSource<TESExitFurnitureEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 500);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spFurnitureExited->GetFormType(), arEvt.spFurnitureExited);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnExitFurnitureEventC,
                                        SingleObjectRefrHandleArgument(arEvt.spActionRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESActiveEffectApplyRemoveEvent &arEvt,
                                                     BSTEventSource<TESActiveEffectApplyRemoveEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 512);

    if (arEvt.hTarget && arEvt.usActiveEffectUniqueID != TESActiveEffectApplyRemoveEvent::usInvalidUniqueID_C) {
        Actor *const pActor = arEvt.hTarget->IsActor();
        if (pActor) {
            const unsigned __int64 hEffectHandle =
                HandlePolicy::GetHandleForActiveEffectID(arEvt.usActiveEffectUniqueID, pActor->GetFormID());
            auto eventArgs = [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 524);
                arArgs.SetSize(2);

                if (arEvt.hTarget && arEvt.hTarget->IsActor())
                    arArgs[0] = BSScript::TypeTraits<Actor *>::CreateVarFromValue(arEvt.hTarget->IsActor(), *pVM);
                else
                    arArgs[0] = BSScript::Variable::QNoneValue();
                if (arEvt.hCaster && arEvt.hCaster->IsActor())
                    arArgs[1] = BSScript::TypeTraits<Actor *>::CreateVarFromValue(arEvt.hCaster->IsActor(), *pVM);
                else
                    arArgs[1] = BSScript::Variable::QNoneValue();
                return true;
            };

            if (arEvt.bIsApplied) {
                rObjectBindPolicy.InitScripts(hEffectHandle);
                pVM->SendEvent(hEffectHandle, sOnEffectStartEventNameC, eventArgs, nullptr);
            } else {
                pVM->SendEvent(hEffectHandle, sOnEffectFinishEventNameC, eventArgs, nullptr);
                rGameVM.ForceReleaseObject(hEffectHandle);
            }
        }
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESActorLocationChangeEvent &arEvt,
                                                     BSTEventSource<TESActorLocationChangeEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 572);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hRef->GetFormType(), arEvt.hRef);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnLocationChangeEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 576);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<BGSLocation *>::CreateVarFromValue(arEvt.pOldLoc, *pVM);
            arArgs[1] = BSScript::TypeTraits<BGSLocation *>::CreateVarFromValue(arEvt.pNewLoc, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESBookReadEvent &arEvt, BSTEventSource<TESBookReadEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 593);
    const bool bHasValidUniqueID = arEvt.usUniqueID != 0;
    if (bHasValidUniqueID) {
        const unsigned __int64 hObjHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usUniqueID, arEvt.uiBaseID);
        pVM->SendEvent(hObjHandle, sOnReadEventC, BSScript::ZeroFunctionArguments, nullptr);
    }
    if (arEvt.hRef) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hRef->GetFormType(), arEvt.hRef);
        if (bHasValidUniqueID)
            rGameVM.SendEventToRelated(hObjHandle, sOnReadEventC, BSScript::ZeroFunctionArguments, nullptr);
        else
            rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnReadEventC, BSScript::ZeroFunctionArguments, nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESCellAttachDetachEvent &arEvt, BSTEventSource<TESCellAttachDetachEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 620);
    if (arEvt.hObj) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hObj->GetFormType(), arEvt.hObj);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, arEvt.bAttached ? sOnCellAttachEventC : sOnCellDetachEventC,
                                            BSScript::ZeroFunctionArguments, nullptr);
        if (!arEvt.bAttached)
            rHandlePolicy.UpdatePersistence();
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESCellFullyLoadedEvent &arEvt, BSTEventSource<TESCellFullyLoadedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 638);
    if (arEvt.pCell) {
        arEvt.pCell->ForEachReference([this](TESObjectREFR *apObj) -> BSContainer::ForEachResult {
            if (apObj && !apObj->GetDeleted()) {
                const unsigned __int64 hObj = rHandlePolicy.GetHandleForObject(apObj->GetFormType(), apObj);
                rGameVM.SendEventToObjectAndRelated(hObj, sOnCellLoadEventC, BSScript::ZeroFunctionArguments, nullptr);
            }
            return BSContainer::Continue;
        });
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESCombatEvent &arEvt, BSTEventSource<TESCombatEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 661);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hActor->GetFormType(), arEvt.hActor);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnCombatStateChangedEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 665);
            arArgs.SetSize(2);

            Actor *pTarget = arEvt.hTargetActor ? arEvt.hTargetActor->IsActor() : 0;
            if (!pTarget && arEvt.eNewState != ACTOR_COMBAT_STATE_NONE) {
                Actor *pActor = arEvt.hActor->IsActor();
                if (pActor) {
                    CombatGroup *pGroup = pActor->GetCombatGroup();
                    if (pGroup && !pGroup->IsEmpty())
                        pTarget = pGroup->FindClosestTargetToLocation(pActor->GetWorldLocation(), 0, false);
                }
            }

            arArgs[0] = BSScript::TypeTraits<Actor *>::CreateVarFromValue(pTarget, *pVM);
            arArgs[1] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.eNewState, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESCommandModeCompleteCommandEvent &arEvt,
                                                     BSTEventSource<TESCommandModeCompleteCommandEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 696);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnCommandModeCompleteCommandEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 700);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.iCommand, *pVM);
            arArgs[1] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(arEvt.hTarget, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESCommandModeEnterEvent &arEvt, BSTEventSource<TESCommandModeEnterEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 717);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnCommandModeEnterEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESCommandModeExitEvent &arEvt, BSTEventSource<TESCommandModeExitEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 729);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnCommandModeExitEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESCommandModeGiveCommandEvent &arEvt,
                                                     BSTEventSource<TESCommandModeGiveCommandEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 741);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnCommandModeGiveCommandEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 745);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.iCommand, *pVM);
            arArgs[1] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(arEvt.hTarget, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESDeathEvent &arEvt, BSTEventSource<TESDeathEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 762);

    if (arEvt.hActorDying) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hActorDying->GetFormType(), arEvt.hActorDying);
        if (arEvt.bDead)
            rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnDeathEventC, SingleActorArgument(arEvt.hActorKiller, *pVM), nullptr);
        else
            rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnDyingEventC, SingleActorArgument(arEvt.hActorKiller, *pVM), nullptr);
    }

    if (arEvt.bDead && arEvt.hActorKiller) {
        const unsigned __int64 hObjHandleKiller = rHandlePolicy.GetHandleForObject(arEvt.hActorKiller->GetFormType(), arEvt.hActorKiller);
        rGameVM.SendEventToObjectAndRelated(hObjHandleKiller, sOnKillEventC, SingleActorArgument(arEvt.hActorDying, *pVM), nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESDeferredKillEvent &arEvt, BSTEventSource<TESDeferredKillEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 790);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hActorDying->GetFormType(), arEvt.hActorDying);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnDeferredKill, SingleActorArgument(arEvt.hActorKiller, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESDestructionStageChangedEvent &arEvt,
                                                     BSTEventSource<TESDestructionStageChangedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 805);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hObject->GetFormType(), arEvt.hObject);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnDestructionStageChangedEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 809);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.uiStartingStage, *pVM);
            arArgs[1] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.uiEndingStage, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESEnterBleedoutEvent &arEvt, BSTEventSource<TESEnterBleedoutEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 826);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnEnterBleedoutEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESEnterSneakingEvent &arEvt, BSTEventSource<TESEnterSneakingEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 838);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnEnterSneakingEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESEscortWaitStartEvent &arEvt, BSTEventSource<TESEscortWaitStartEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 850);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnEscortWaitStartEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESEscortWaitStopEvent &arEvt, BSTEventSource<TESEscortWaitStopEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 862);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnEscortWaitStopEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESFurnitureEvent &arEvt, BSTEventSource<TESFurnitureEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 874);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hActor->GetFormType(), arEvt.hActor);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, arEvt.eType == TESFurnitureEvent::FURNITURE_EVENT_ENTER ? sOnSitEventC : sOnGetUpEventC,
        SingleObjectRefrHandleArgument(arEvt.hTargetFurniture, *pVM), nullptr);
    if (arEvt.eType == TESFurnitureEvent::FURNITURE_EVENT_EXIT)
        rHandlePolicy.UpdatePersistence();
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESGrabReleaseEvent &arEvt, BSTEventSource<TESGrabReleaseEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 893);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.pRef->GetFormType(), arEvt.pRef);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, arEvt.bGrabbed ? sOnGrabEventC : sOnReleaseEventC, BSScript::ZeroFunctionArguments,
                                        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESConsciousnessEvent &arEvt, BSTEventSource<TESConsciousnessEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 905);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spTarget->GetFormType(), arEvt.spTarget);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnConsciousnessStateChangedC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 910);
            arArgs.SetSize(1);

            arArgs[0] = BSScript::TypeTraits<bool>::CreateVarFromValue(arEvt.bUnconscious, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLimbCrippleEvent &arEvt, BSTEventSource<TESLimbCrippleEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 925);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spTarget->GetFormType(), arEvt.spTarget);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, arEvt.bPartial ? sOnPartialCrippleEventC : sOnCrippleEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 930);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<const ActorValueInfo *>::CreateVarFromValue(arEvt.pActorValue, *pVM);
            arArgs[1] = BSScript::TypeTraits<bool>::CreateVarFromValue(arEvt.bCrippled, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLoadGameEvent &, BSTEventSource<TESLoadGameEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 948);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPlayerLoadGameEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLocationClearedEvent &arEvt, BSTEventSource<TESLocationClearedEvent> *) {
    if (arEvt.pLoc->QLocationCleared()) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 965);
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.pLoc->GetFormType(), arEvt.pLoc);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnLocationClearedEventC, BSScript::ZeroFunctionArguments, nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLockChangedEvent &arEvt, BSTEventSource<TESLockChangedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 978);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hLockedObject->GetFormType(), arEvt.hLockedObject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnLockStateChangedEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESObjectLoadedEvent &arEvt, BSTEventSource<TESObjectLoadedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 990);

    const unsigned __int64 hObjHandle = HandlePolicy::GetHandleForFormID(arEvt.uiFormID);
    if (arEvt.bLoaded) {
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnLoadEventC, BSScript::ZeroFunctionArguments, nullptr);
    } else {
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnUnloadEventC, BSScript::ZeroFunctionArguments, nullptr);
        rHandlePolicy.UpdatePersistence();
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESObjectREFRTranslationEvent &arEvt,
                                                     BSTEventSource<TESObjectREFRTranslationEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1010);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spRef->GetFormType(), arEvt.spRef);
    switch (arEvt.eType) {
    case TESObjectREFRTranslationEvent::REFR_TRANSLATION_FAIL:
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnTranslationFailedEventC, BSScript::ZeroFunctionArguments, nullptr);
        break;
    case TESObjectREFRTranslationEvent::REFR_TRANSLATION_SUCCESS:
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnTranslationCompleteEventC, BSScript::ZeroFunctionArguments, nullptr);
        break;
    case TESObjectREFRTranslationEvent::REFR_TRANSLATION_ALMOST_DONE:
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnTranslationAlmostCompleteEventC, BSScript::ZeroFunctionArguments, nullptr);
        break;
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESOnPCDialogueTargetEvent &arEvt,
                                                     BSTEventSource<TESOnPCDialogueTargetEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1036);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hRef->GetFormType(), arEvt.hRef);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPlayerDialogueTargetEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESOpenCloseEvent &arEvt, BSTEventSource<TESOpenCloseEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1050);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.pRef->GetFormType(), arEvt.pRef);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, arEvt.bOpened ? sOnOpenEventC : sOnCloseEventC,
                                        SingleObjectRefrHandleArgument(arEvt.pActiveRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESPickpocketFailedEvent &arEvt, BSTEventSource<TESPickpocketFailedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1062);
    const unsigned __int64 ObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spVictimRef->GetFormType(), arEvt.spVictimRef);
    rGameVM.SendEventToObjectAndRelated(ObjHandle, PickPocketFailedEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESQuestInitEvent &arEvt, BSTEventSource<TESQuestInitEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1074);
    TESForm *const pForm = TESForm::GetFormByNumericID(arEvt.uiQuestFormID);
    if (pForm && pForm->GetFormType() == TESQuest::uiTypeID) {
        const TESQuest *const pQuest = static_cast<TESQuest *>(pForm);
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(TESQuest::uiTypeID, pForm);

        // a quest that runs only once keeps its scripts as they are
        const bool bReset = !pQuest->QRunOnce();
        if (bReset) {
            pVM->ResetAllBoundObjects(hObjHandle);

            pQuest->ForEachAlias([this](const BGSBaseAlias *apAlias) -> BSContainer::ForEachResult {
                const unsigned __int64 hAliasHandle = rHandlePolicy.GetHandleForObject(BGSBaseAlias::uiTypeID, apAlias);
                pVM->ResetAllBoundObjects(hAliasHandle);

                return BSContainer::Continue;
            });
        }

        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnQuestInitEventC, BSScript::ZeroFunctionArguments, nullptr);
        if (bReset)
            rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnResetEventC, BSScript::ZeroFunctionArguments, nullptr);

        pQuest->ForEachAlias([this, &bReset](const BGSBaseAlias *apAlias) -> BSContainer::ForEachResult {
            const unsigned __int64 hAliasHandle = rHandlePolicy.GetHandleForObject(BGSBaseAlias::uiTypeID, apAlias);
            rGameVM.SendEventToObjectAndRelated(hAliasHandle, sOnAliasInitEventC, BSScript::ZeroFunctionArguments, nullptr);
            if (bReset)
                rGameVM.SendEventToObjectAndRelated(hAliasHandle, sOnAliasResetEventC, BSScript::ZeroFunctionArguments, nullptr);
            return BSContainer::Continue;
        });

        const BGSStoryEvent *const pEvent = pQuest->QStartingEventData();
        if (pEvent)
            TranslateAndDispatchStoryEvent(hObjHandle, *pEvent, *pVM);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESResetEvent &arEvt, BSTEventSource<TESResetEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1123);

    if (!arEvt.hObject->GetDeleted()) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hObject->GetFormType(), arEvt.hObject);

        // the scripts start again from the values of their properties
        pVM->ResetAllBoundObjects(hObjHandle);

        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnResetEventC, BSScript::ZeroFunctionArguments, nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESSellEvent &arEvt, BSTEventSource<TESSellEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1144);
    const unsigned __int64 hObjHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usUniqueID, arEvt.uiBuyerID);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnSellEventC, SingleActorArgument(arEvt.hSellerActor, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESSpellCastEvent &arEvt, BSTEventSource<TESSpellCastEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1156);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hCaster->GetFormType(), arEvt.hCaster);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnSpellCastEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1160);

            TESForm *pSpell = 0;
            if (arEvt.uiSpellFormID) {
                pSpell = TESForm::GetFormByNumericID(arEvt.uiSpellFormID);

                // only what scripts know as a spell
                if (pSpell->GetFormType() != SPEL_ID && pSpell->GetFormType() != ENCH_ID && pSpell->GetFormType() != ALCH_ID &&
                    pSpell->GetFormType() != INGR_ID)
                    pSpell = 0;
            }

            arArgs.SetSize(1);

            arArgs[0] = BSScript::TypeTraits<TESForm *>::CreateVarFromValue(pSpell, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESSwitchRaceCompleteEvent &arEvt,
                                                     BSTEventSource<TESSwitchRaceCompleteEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1189);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hSubject->GetFormType(), arEvt.hSubject);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnRaceSwitchCompleteEventC, BSScript::ZeroFunctionArguments, nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESTrapHitEvent &arEvt, BSTEventSource<TESTrapHitEvent> *) {
    Actor *const pActor = arEvt.hActionRef->IsActor();
    if (pActor && !pActor->IsDead(false)) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1205);
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hTrigger->GetFormType(), arEvt.hTrigger);
        switch (arEvt.eEventType) {
        case TESTrapHitEvent::TRAP_HIT_START: {
            auto trapHitArgs = [this, &arEvt](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1213);
                arArgs.SetSize(10);

                arArgs[0] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(arEvt.hActionRef, *pVM);
                arArgs[1] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.trapVelocity(0), *pVM);
                arArgs[2] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.trapVelocity(1), *pVM);
                arArgs[3] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.trapVelocity(2), *pVM);
                arArgs[4] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.trapLocation(0), *pVM);
                arArgs[5] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.trapLocation(1), *pVM);
                arArgs[6] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.trapLocation(2), *pVM);
                arArgs[7] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.eMaterial, *pVM);
                arArgs[8] = BSScript::TypeTraits<bool>::CreateVarFromValue(arEvt.bInitialHit, *pVM);
                arArgs[9] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.eMotionType, *pVM);
                return true;
            };
            rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnTrapHitStartEventC, trapHitArgs, nullptr);
            break;
        }
        case TESTrapHitEvent::TRAP_HIT_END:
            rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnTrapHitStopEventC, SingleObjectRefrHandleArgument(arEvt.hActionRef, *pVM),
                                                nullptr);
            break;
        }
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESTriggerEnterEvent &arEvt, BSTEventSource<TESTriggerEnterEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1261);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hTrigger->GetFormType(), arEvt.hTrigger);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnTriggerEnterEventC, SingleObjectRefrHandleArgument(arEvt.hActionRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESTriggerLeaveEvent &arEvt, BSTEventSource<TESTriggerLeaveEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1273);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.hTrigger->GetFormType(), arEvt.hTrigger);
    rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnTriggerLeaveEventC, SingleObjectRefrHandleArgument(arEvt.hActionRef, *pVM), nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
                                                     BSTEventSource<Workshop::ItemDestroyedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1285);
    if (arEvt.spWorkshop) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spWorkshop->GetFormType(), arEvt.spWorkshop);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnWorkshopObjectDestroyedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spObjectDestroyed, *pVM), nullptr);

        const unsigned __int64 hSecondaryObjHandle =
            rHandlePolicy.GetHandleForObject(arEvt.spObjectDestroyed->GetFormType(), arEvt.spObjectDestroyed);
        rGameVM.SendEventToObjectAndRelated(hSecondaryObjHandle, sOnWorkshopObjectDestroyedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spWorkshop, *pVM), nullptr);

        rHandlePolicy.UpdatePersistence();
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::ItemMovedEvent &arEvt, BSTEventSource<Workshop::ItemMovedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1306);
    if (arEvt.spWorkshop) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spWorkshop->GetFormType(), arEvt.spWorkshop);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnWorkshopObjectMovedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spMovedItem, *pVM), nullptr);

        const unsigned __int64 hSecondaryObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spMovedItem->GetFormType(), arEvt.spMovedItem);
        rGameVM.SendEventToObjectAndRelated(hSecondaryObjHandle, sOnWorkshopObjectMovedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spWorkshop, *pVM), nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::ItemPlacedEvent &arEvt, BSTEventSource<Workshop::ItemPlacedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1325);
    if (arEvt.spWorkshop) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spWorkshop->GetFormType(), arEvt.spWorkshop);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnWorkshopObjectPlacedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spPlacedItem, *pVM), nullptr);

        const unsigned __int64 hSecondaryObjHandle =
            rHandlePolicy.GetHandleForObject(arEvt.spPlacedItem->GetFormType(), arEvt.spPlacedItem);
        rGameVM.SendEventToObjectAndRelated(hSecondaryObjHandle, sOnWorkshopObjectPlacedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spWorkshop, *pVM), nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
                                                     BSTEventSource<Workshop::ItemRepairedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1346);
    if (arEvt.spWorkshop) {
        const unsigned __int64 ObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spWorkshop->GetFormType(), arEvt.spWorkshop);
        rGameVM.SendEventToObjectAndRelated(ObjHandle, sOnWorkshopObjectRepairedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spRepairedItem, *pVM), nullptr);

        const unsigned __int64 hSecondaryObjHandle =
            rHandlePolicy.GetHandleForObject(arEvt.spRepairedItem->GetFormType(), arEvt.spRepairedItem);
        rGameVM.SendEventToObjectAndRelated(hSecondaryObjHandle, sOnWorkshopObjectRepairedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spWorkshop, *pVM), nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
                                                     BSTEventSource<Workshop::ItemGrabbedEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1367);
    if (arEvt.spWorkshop) {
        const unsigned __int64 ObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spWorkshop->GetFormType(), arEvt.spWorkshop);
        rGameVM.SendEventToObjectAndRelated(ObjHandle, sOnWorkshopObjectGrabbedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spGrabbedItem, *pVM), nullptr);

        const unsigned __int64 hSecondaryObjHandle =
            rHandlePolicy.GetHandleForObject(arEvt.spGrabbedItem->GetFormType(), arEvt.spGrabbedItem);
        rGameVM.SendEventToObjectAndRelated(hSecondaryObjHandle, sOnWorkshopObjectGrabbedEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spWorkshop, *pVM), nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::PowerOffEvent &arEvt, BSTEventSource<Workshop::PowerOffEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1386);
    if (arEvt.spItem) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spItem->GetFormType(), arEvt.spItem);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPowerOffEventC, BSScript::ZeroFunctionArguments, nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::PowerOnEvent &arEvt, BSTEventSource<Workshop::PowerOnEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1401);
    if (arEvt.spItem) {
        const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spItem->GetFormType(), arEvt.spItem);
        rGameVM.SendEventToObjectAndRelated(hObjHandle, sOnPowerOnEventC,
                                            SingleObjectRefrHandleArgument(arEvt.spPowerSource, *pVM), nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const WorkshopNPCTransferEvent &arEvt, BSTEventSource<WorkshopNPCTransferEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1416);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spWNPCRef->GetFormType(), arEvt.spWNPCRef);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnWorkshopNPCTransferC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1420);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<const BGSLocation *>::CreateVarFromValue(arEvt.pLocation, *pVM);
            arArgs[1] = BSScript::TypeTraits<const BGSKeyword *>::CreateVarFromValue(arEvt.pActionKW, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                                     BSTEventSource<Workshop::WorkshopModeEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1440);
    if (arEvt.spWorkshop) {
        const unsigned __int64 ObjHandle = rHandlePolicy.GetHandleForObject(arEvt.spWorkshop->GetFormType(), arEvt.spWorkshop);
        rGameVM.SendEventToObjectAndRelated(ObjHandle, sOnWorkshopModeEvent, SingleSimpleArgument<bool>(arEvt.Start, *pVM), nullptr);
    }
    return Continue;
}

BSEventNotifyControl BasicEventHandler::ProcessEvent(const PlayerDifficultySettingChanged::Event &arEvt,
                                                     BSTEventSource<PlayerDifficultySettingChanged::Event> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1455);
    const unsigned __int64 hObjHandle = rHandlePolicy.GetHandleForObject(pPlayer->GetFormType(), pPlayer);
    rGameVM.SendEventToObjectAndRelated(
        hObjHandle, sOnDifficultyChangedEventC,
        [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1459);
            arArgs.SetSize(2);

            arArgs[0] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.OldDifficulty, *pVM);
            arArgs[1] = BSScript::TypeTraits<int>::CreateVarFromValue(arEvt.NewDifficulty, *pVM);
            return true;
        },
        nullptr);
    return Continue;
}

}  // namespace GameScript
