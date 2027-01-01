#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class GameVM;
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
struct TESActivateEvent;
struct TESActiveEffectApplyRemoveEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESConsciousnessEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
struct WorkshopNPCTransferEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
class BasicEventHandler;
class FragmentSystem;
class HandlePolicy;
class ObjectBindPolicy;
}

namespace PlayerDifficultySettingChanged {
struct Event;
}

namespace RadioManager {
struct PipboyTransmitterDetectionEvent;
}

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemGrabbedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct WorkshopModeEvent;
}

namespace GameScript {

class BasicEventHandler : public BSTSingletonSDM<BasicEventHandler, BSTSingletonSDMOpStaticBuffer>,
                          private BSTEventSink<BGSLocationLoadedEvent>,
                          private BSTEventSink<BGSOnPlayerCompanionDismiss>,
                          private BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
                          private BSTEventSink<BGSOnPlayerFallLongDistances>,
                          private BSTEventSink<BGSOnPlayerFireWeaponEvent>,
                          private BSTEventSink<BGSOnPlayerHealTeammateEvent>,
                          private BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
                          private BSTEventSink<BGSOnPlayerCreateRobotEvent>,
                          private BSTEventSink<BGSOnPlayerModRobotEvent>,
                          private BSTEventSink<BGSOnPlayerSwimmingEvent>,
                          private BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
                          private BSTEventSink<BGSOnSpeechChallengeAvailable>,
                          private BSTEventSink<PlayerDifficultySettingChanged::Event>,
                          private BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
                          private BSTEventSink<TESActiveEffectApplyRemoveEvent>,
                          private BSTEventSink<TESActivateEvent>,
                          private BSTEventSink<TESActorLocationChangeEvent>,
                          private BSTEventSink<TESBookReadEvent>,
                          private BSTEventSink<TESCellAttachDetachEvent>,
                          private BSTEventSink<TESCellFullyLoadedEvent>,
                          private BSTEventSink<TESCombatEvent>,
                          private BSTEventSink<TESCommandModeCompleteCommandEvent>,
                          private BSTEventSink<TESCommandModeEnterEvent>,
                          private BSTEventSink<TESCommandModeExitEvent>,
                          private BSTEventSink<TESCommandModeGiveCommandEvent>,
                          private BSTEventSink<TESDeathEvent>,
                          private BSTEventSink<TESDeferredKillEvent>,
                          private BSTEventSink<TESDestructionStageChangedEvent>,
                          private BSTEventSink<TESEnterBleedoutEvent>,
                          private BSTEventSink<TESEnterSneakingEvent>,
                          private BSTEventSink<TESEscortWaitStartEvent>,
                          private BSTEventSink<TESEscortWaitStopEvent>,
                          private BSTEventSink<TESExitFurnitureEvent>,
                          private BSTEventSink<TESFurnitureEvent>,
                          private BSTEventSink<TESGrabReleaseEvent>,
                          private BSTEventSink<TESConsciousnessEvent>,
                          private BSTEventSink<TESLimbCrippleEvent>,
                          private BSTEventSink<TESLoadGameEvent>,
                          private BSTEventSink<TESLocationClearedEvent>,
                          private BSTEventSink<TESLockChangedEvent>,
                          private BSTEventSink<TESObjectLoadedEvent>,
                          private BSTEventSink<TESObjectREFRTranslationEvent>,
                          private BSTEventSink<TESOnPCDialogueTargetEvent>,
                          private BSTEventSink<TESOpenCloseEvent>,
                          private BSTEventSink<TESPickpocketFailedEvent>,
                          private BSTEventSink<TESQuestInitEvent>,
                          private BSTEventSink<TESResetEvent>,
                          private BSTEventSink<TESSellEvent>,
                          private BSTEventSink<TESSpellCastEvent>,
                          private BSTEventSink<TESSwitchRaceCompleteEvent>,
                          private BSTEventSink<TESTrapHitEvent>,
                          private BSTEventSink<TESTriggerEnterEvent>,
                          private BSTEventSink<TESTriggerLeaveEvent>,
                          private BSTEventSink<Workshop::ItemDestroyedEvent>,
                          private BSTEventSink<Workshop::ItemMovedEvent>,
                          private BSTEventSink<Workshop::ItemPlacedEvent>,
                          private BSTEventSink<Workshop::ItemRepairedEvent>,
                          private BSTEventSink<Workshop::ItemGrabbedEvent>,
                          private BSTEventSink<Workshop::PowerOffEvent>,
                          private BSTEventSink<Workshop::PowerOnEvent>,
                          private BSTEventSink<WorkshopNPCTransferEvent>,
                          private BSTEventSink<Workshop::WorkshopModeEvent> {
    BasicEventHandler(const BasicEventHandler &apGameVM);
public:
    BasicEventHandler(GameVM *apGameVM);
    virtual ~BasicEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent &, BSTEventSource<Workshop::WorkshopModeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const WorkshopNPCTransferEvent &, BSTEventSource<WorkshopNPCTransferEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOnEvent &, BSTEventSource<Workshop::PowerOnEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOffEvent &, BSTEventSource<Workshop::PowerOffEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemGrabbedEvent &, BSTEventSource<Workshop::ItemGrabbedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemRepairedEvent &, BSTEventSource<Workshop::ItemRepairedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemPlacedEvent &, BSTEventSource<Workshop::ItemPlacedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemMovedEvent &, BSTEventSource<Workshop::ItemMovedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemDestroyedEvent &, BSTEventSource<Workshop::ItemDestroyedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent &, BSTEventSource<TESTriggerLeaveEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerEnterEvent &, BSTEventSource<TESTriggerEnterEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESTrapHitEvent &, BSTEventSource<TESTrapHitEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSwitchRaceCompleteEvent &, BSTEventSource<TESSwitchRaceCompleteEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSpellCastEvent &, BSTEventSource<TESSpellCastEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSellEvent &, BSTEventSource<TESSellEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESResetEvent &, BSTEventSource<TESResetEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestInitEvent &, BSTEventSource<TESQuestInitEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESPickpocketFailedEvent &, BSTEventSource<TESPickpocketFailedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent &, BSTEventSource<TESOpenCloseEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESOnPCDialogueTargetEvent &, BSTEventSource<TESOnPCDialogueTargetEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectREFRTranslationEvent &, BSTEventSource<TESObjectREFRTranslationEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectLoadedEvent &, BSTEventSource<TESObjectLoadedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESLockChangedEvent &, BSTEventSource<TESLockChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent &, BSTEventSource<TESLocationClearedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent &, BSTEventSource<TESLoadGameEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent &, BSTEventSource<TESLimbCrippleEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESConsciousnessEvent &, BSTEventSource<TESConsciousnessEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESGrabReleaseEvent &, BSTEventSource<TESGrabReleaseEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent &, BSTEventSource<TESFurnitureEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESExitFurnitureEvent &, BSTEventSource<TESExitFurnitureEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStopEvent &, BSTEventSource<TESEscortWaitStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStartEvent &, BSTEventSource<TESEscortWaitStartEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterSneakingEvent &, BSTEventSource<TESEnterSneakingEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterBleedoutEvent &, BSTEventSource<TESEnterBleedoutEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent &, BSTEventSource<TESDestructionStageChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESDeferredKillEvent &, BSTEventSource<TESDeferredKillEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESDeathEvent &, BSTEventSource<TESDeathEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeGiveCommandEvent &, BSTEventSource<TESCommandModeGiveCommandEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeExitEvent &, BSTEventSource<TESCommandModeExitEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeEnterEvent &, BSTEventSource<TESCommandModeEnterEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeCompleteCommandEvent &,
                                              BSTEventSource<TESCommandModeCompleteCommandEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCombatEvent &, BSTEventSource<TESCombatEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCellFullyLoadedEvent &, BSTEventSource<TESCellFullyLoadedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESCellAttachDetachEvent &, BSTEventSource<TESCellAttachDetachEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESBookReadEvent &, BSTEventSource<TESBookReadEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESActorLocationChangeEvent &, BSTEventSource<TESActorLocationChangeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESActivateEvent &, BSTEventSource<TESActivateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyTransmitterDetectionEvent &,
                                              BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event &,
                                              BSTEventSource<PlayerDifficultySettingChanged::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnSpeechChallengeAvailable &, BSTEventSource<BGSOnSpeechChallengeAvailable> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerUseWorkBenchEvent &, BSTEventSource<BGSOnPlayerUseWorkBenchEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerSwimmingEvent &, BSTEventSource<BGSOnPlayerSwimmingEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModRobotEvent &, BSTEventSource<BGSOnPlayerModRobotEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModArmorWeaponEvent &, BSTEventSource<BGSOnPlayerModArmorWeaponEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerHealTeammateEvent &, BSTEventSource<BGSOnPlayerHealTeammateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFireWeaponEvent &, BSTEventSource<BGSOnPlayerFireWeaponEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFallLongDistances &, BSTEventSource<BGSOnPlayerFallLongDistances> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerEnterVertibirdEvent &, BSTEventSource<BGSOnPlayerEnterVertibirdEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCreateRobotEvent &, BSTEventSource<BGSOnPlayerCreateRobotEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCompanionDismiss &, BSTEventSource<BGSOnPlayerCompanionDismiss> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSLocationLoadedEvent &, BSTEventSource<BGSLocationLoadedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESActiveEffectApplyRemoveEvent &, BSTEventSource<TESActiveEffectApplyRemoveEvent> *);
private:
    BasicEventHandler &operator=(const BasicEventHandler &);
    GameVM &rGameVM;
    FragmentSystem &rFragmentSystem;
    HandlePolicy &rHandlePolicy;
    ObjectBindPolicy &rObjectBindPolicy;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

}  // namespace GameScript
