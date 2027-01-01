#pragma once
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/misc/handlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/hitdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "shared/sharedenums.h"

class ActorValueInfo;
class BGSKeyword;
class BGSLocation;
class BSFixedString;
class BSStorage;
class HandleManager;
class TESBoundObject;
class TESHitEvent;
class TESObjectCELL;
class TESObjectREFR;
struct BGSEventProcessedEvent;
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
struct BGSRadiationDamageEvent;
struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESActivateEvent;
struct TESActiveEffectApplyRemoveEvent;
struct TESActorLocationChangeEvent;
struct TESBeginDelayedDLCLoadEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCellReadyToApplyDecalsEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESConsciousnessEvent;
struct TESContainerChangedEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEquipEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESInitScriptEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESMagicEffectApplyEvent;
struct TESMagicWardHitEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESPickNewIdleEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESQuestStageEvent;
struct TESQuestStageItemDoneEvent;
struct TESQuestStartStopEvent;
struct TESResetEvent;
struct TESResolveNPCTemplatesEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESSellEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTopicInfoEvent;
struct TESTrackedStatsEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerEvent;
struct TESTriggerLeaveEvent;
struct TESUniqueIDChangeEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
struct TerminalMenuItemRunEvent;
struct WorkshopNPCTransferEvent;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace REFREventCallbacks { class IEventCallback; class IEventCallbackFactory; template <class T> class ConcreteEventCallbackFactory; }
template <class T> class BSTEventSink;

namespace REFREventCallbacks {

class IEventCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IEventCallback();
    virtual void operator()() = 0;
    virtual bool Save(BSStorage &arkStorage) const;
protected:
    virtual const BSFixedString &GetType() const = 0;
    virtual bool Load(const BSStorage &);
public:
    static bool LoadAndCreate(const BSStorage &akStorage, BSTSmartPointer<REFREventCallbacks::IEventCallback> &arpNewCallback);
};

class IEventCallbackFactory {
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<REFREventCallbacks::IEventCallback> &) const = 0;
    virtual const char *GetCallbackType() const = 0;
    virtual REFREventCallbacks::IEventCallbackFactory *GetNext() const = 0;
    virtual void SetNext(REFREventCallbacks::IEventCallbackFactory *) = 0;
    IEventCallbackFactory() {}
    static REFREventCallbacks::IEventCallbackFactory *GetFactory(const char *apType);
protected:
    static void RegisterFactory(REFREventCallbacks::IEventCallbackFactory *apFactory);
    static void UnregisterFactory(const REFREventCallbacks::IEventCallbackFactory *apFactory);
};

template <class T>
class ConcreteEventCallbackFactory : public REFREventCallbacks::IEventCallbackFactory {
    ConcreteEventCallbackFactory(const REFREventCallbacks::ConcreteEventCallbackFactory<T> &apType);
public:
    ConcreteEventCallbackFactory(const char *apType) : pNext(0) {
        strncpy_s(pType, apType, sizeof(pType) - 1);
        RegisterFactory(this);
    }
    virtual ~ConcreteEventCallbackFactory() { UnregisterFactory(this); }
    virtual void Create(BSTSmartPointer<REFREventCallbacks::IEventCallback> &apNewObj) const { apNewObj = new T; }
    virtual const char *GetCallbackType() const { return pType; }
    virtual REFREventCallbacks::IEventCallbackFactory *GetNext() const { return pNext; }
    virtual void SetNext(REFREventCallbacks::IEventCallbackFactory *apFactory) {
        if (pNext)
            apFactory->SetNext(pNext);
        pNext = apFactory;
    }
private:
    REFREventCallbacks::ConcreteEventCallbackFactory<T> &operator=(const REFREventCallbacks::ConcreteEventCallbackFactory<T> &);
    char pType[80];
    REFREventCallbacks::IEventCallbackFactory *pNext;
};

}  // namespace REFREventCallbacks

struct BGSEventProcessedEvent {
private:
    BGSEventProcessedEvent(const BGSEventProcessedEvent &);
public:
    BGSEventProcessedEvent(unsigned int auiEventID, bool abStartedQuest) : uiEventID(auiEventID), bStartedQuest(abStartedQuest) {}
private:
    BGSEventProcessedEvent &operator=(const BGSEventProcessedEvent &);
public:
    unsigned int uiEventID;
    bool bStartedQuest;
};

struct HolotapeChatterEvent {
private:
    HolotapeChatterEvent(const HolotapeChatterEvent &);
public:
    HolotapeChatterEvent(const NiPointer<TESObjectREFR> &aspRef, const NiPointer<TESObjectREFR> &aspTapeRef, const char *apChatter,
                         float afNumericData, unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID)
        : spRef(aspRef), strChatter(apChatter), fNumericData(afNumericData), spTapeRef(aspTapeRef), uiTapeBaseID(auiTapeBaseID),
          usTapeUniqueID(ausTapeUniqueID) {}
private:
    HolotapeChatterEvent &operator=(const HolotapeChatterEvent &);
public:
    NiPointer<TESObjectREFR> spRef;
    BSFixedString strChatter;
    float fNumericData;
    NiPointer<TESObjectREFR> spTapeRef;
    unsigned int uiTapeBaseID;
    unsigned short usTapeUniqueID;
};

struct HolotapePlayEvent {
private:
    HolotapePlayEvent(const HolotapePlayEvent &);
public:
    HolotapePlayEvent(TESObjectREFR *apHolotapeOriginalRef, TESObjectREFR *apTerminal, unsigned int auiHolotapeBaseID,
                      unsigned short ausHolotapeRefID)
        : spHolotapeOriginalRef(apHolotapeOriginalRef), spTerminal(apTerminal), uiHolotapeBaseID(auiHolotapeBaseID),
          usHolotapeRefID(ausHolotapeRefID) {}
private:
    HolotapePlayEvent &operator=(const HolotapePlayEvent &);
public:
    NiPointer<TESObjectREFR> spHolotapeOriginalRef;
    NiPointer<TESObjectREFR> spTerminal;
    unsigned int uiHolotapeBaseID;
    unsigned short usHolotapeRefID;
};

struct TerminalMenuItemRunEvent {
private:
    TerminalMenuItemRunEvent(const TerminalMenuItemRunEvent &);
public:
    TerminalMenuItemRunEvent(unsigned int auiTerminalFormID, unsigned short ausMenuItemID, TESObjectREFR &arTargetRef,
                             const BSTSmartPointer<REFREventCallbacks::IEventCallback> &arspCallback)
        : spCallback(arspCallback), rTargetRef(arTargetRef), uiTerminalFormID(auiTerminalFormID), usMenuItemID(ausMenuItemID) {}
private:
    TerminalMenuItemRunEvent &operator=(const TerminalMenuItemRunEvent &);
public:
    BSTSmartPointer<REFREventCallbacks::IEventCallback> spCallback;
    TESObjectREFR &rTargetRef;
    unsigned int uiTerminalFormID;
    unsigned short usMenuItemID;
};

struct TESActivateEvent {
private:
    TESActivateEvent(const TESActivateEvent &);
public:
    TESActivateEvent(const NiPointer<TESObjectREFR> &ahObjectActivated, const NiPointer<TESObjectREFR> &ahActionRef)
        : hObjectActivated(ahObjectActivated), hActionRef(ahActionRef) {}
private:
    TESActivateEvent &operator=(const TESActivateEvent &);
public:
    NiPointer<TESObjectREFR> hObjectActivated;
    NiPointer<TESObjectREFR> hActionRef;
};

struct TESExitFurnitureEvent {
private:
    TESExitFurnitureEvent(const TESExitFurnitureEvent &);
public:
    TESExitFurnitureEvent(const NiPointer<TESObjectREFR> &aspFurnitureExited, const NiPointer<TESObjectREFR> &aspActionRef)
        : spFurnitureExited(aspFurnitureExited), spActionRef(aspActionRef) {}
private:
    TESExitFurnitureEvent &operator=(const TESExitFurnitureEvent &);
public:
    NiPointer<TESObjectREFR> spFurnitureExited;
    NiPointer<TESObjectREFR> spActionRef;
};

struct TESActiveEffectApplyRemoveEvent {
private:
    TESActiveEffectApplyRemoveEvent(const TESActiveEffectApplyRemoveEvent &);
public:
    TESActiveEffectApplyRemoveEvent(const NiPointer<TESObjectREFR> &ahCaster, const NiPointer<TESObjectREFR> &ahTarget,
                                    unsigned short ausActiveEffectUniqueID, bool abIsApplied)
        : hCaster(ahCaster), hTarget(ahTarget), usActiveEffectUniqueID(ausActiveEffectUniqueID), bIsApplied(abIsApplied) {}
private:
    TESActiveEffectApplyRemoveEvent &operator=(const TESActiveEffectApplyRemoveEvent &);
public:
    static const unsigned short usInvalidUniqueID_C = 0;
    NiPointer<TESObjectREFR> hCaster;
    NiPointer<TESObjectREFR> hTarget;
    unsigned short usActiveEffectUniqueID;
    bool bIsApplied;
};

struct TESActorLocationChangeEvent {
private:
    TESActorLocationChangeEvent(const TESActorLocationChangeEvent &);
public:
    TESActorLocationChangeEvent(const NiPointer<TESObjectREFR> &ahRef, BGSLocation *apOldLoc, BGSLocation *apNewLoc)
        : hRef(ahRef), pOldLoc(apOldLoc), pNewLoc(apNewLoc) {}
private:
    TESActorLocationChangeEvent &operator=(const TESActorLocationChangeEvent &);
public:
    NiPointer<TESObjectREFR> hRef;
    BGSLocation *pOldLoc;
    BGSLocation *pNewLoc;
};

struct TESBeginDelayedDLCLoadEvent {
private:
    TESBeginDelayedDLCLoadEvent(const TESBeginDelayedDLCLoadEvent &);
public:
    TESBeginDelayedDLCLoadEvent();
private:
    TESBeginDelayedDLCLoadEvent &operator=(const TESBeginDelayedDLCLoadEvent &);
};

struct TESBookReadEvent {
private:
    TESBookReadEvent(const TESBookReadEvent &);
public:
    TESBookReadEvent(const NiPointer<TESObjectREFR> &ahRef, unsigned short ausUniqueID, unsigned int auiBaseID)
        : hRef(ahRef), uiBaseID(auiBaseID), usUniqueID(ausUniqueID) {}
private:
    TESBookReadEvent &operator=(const TESBookReadEvent &);
public:
    NiPointer<TESObjectREFR> hRef;
    unsigned int uiBaseID;
    unsigned short usUniqueID;
};

struct TESCellAttachDetachEvent {
private:
    TESCellAttachDetachEvent(const TESCellAttachDetachEvent &);
public:
    TESCellAttachDetachEvent(const NiPointer<TESObjectREFR> &ahObj, bool abAttached) : hObj(ahObj), bAttached(abAttached) {}
private:
    TESCellAttachDetachEvent &operator=(const TESCellAttachDetachEvent &);
public:
    NiPointer<TESObjectREFR> hObj;
    bool bAttached;
};

struct TESCellFullyLoadedEvent {
private:
    TESCellFullyLoadedEvent(const TESCellFullyLoadedEvent &apCell);
public:
    TESCellFullyLoadedEvent(TESObjectCELL *apCell) : pCell(apCell) {}
private:
    TESCellFullyLoadedEvent &operator=(const TESCellFullyLoadedEvent &);
public:
    TESObjectCELL *pCell;
};

struct TESCellReadyToApplyDecalsEvent {
private:
    TESCellReadyToApplyDecalsEvent(const TESCellReadyToApplyDecalsEvent &apCell);
public:
    TESCellReadyToApplyDecalsEvent(TESObjectCELL *apCell) : pCell(apCell) {}
private:
    TESCellReadyToApplyDecalsEvent &operator=(const TESCellReadyToApplyDecalsEvent &);
public:
    TESObjectCELL *pCell;
};

struct TESCombatEvent {
    typedef ACTOR_COMBAT_STATE CombatState;
private:
    TESCombatEvent(const TESCombatEvent &);
public:
    TESCombatEvent(const NiPointer<TESObjectREFR> &ahActor, const NiPointer<TESObjectREFR> &ahTarget, ACTOR_COMBAT_STATE aeNewState)
        : hActor(ahActor), hTargetActor(ahTarget), eNewState(aeNewState) {}
private:
    TESCombatEvent &operator=(const TESCombatEvent &);
public:
    NiPointer<TESObjectREFR> hActor;
    NiPointer<TESObjectREFR> hTargetActor;
    ACTOR_COMBAT_STATE eNewState;
};

struct TESContainerChangedEvent {
private:
    TESContainerChangedEvent(const TESContainerChangedEvent &);
public:
    TESContainerChangedEvent(unsigned int auiOldContainerFormID, unsigned int auiNewContainerFormID, unsigned int auiBaseObjFormID,
                             int aiItemCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID)
        : uiOldContainerFormID(auiOldContainerFormID), uiNewContainerFormID(auiNewContainerFormID), uiBaseObjFormID(auiBaseObjFormID),
          iItemCount(aiItemCount), uiReferenceFormID(auiReferenceFormID), usUniqueID(ausUniqueID) {}
private:
    TESContainerChangedEvent &operator=(const TESContainerChangedEvent &);
public:
    unsigned int uiOldContainerFormID;
    unsigned int uiNewContainerFormID;
    unsigned int uiBaseObjFormID;
    int iItemCount;
    unsigned int uiReferenceFormID;
    unsigned short usUniqueID;
};

struct TESDeferredKillEvent {
private:
    TESDeferredKillEvent(const TESDeferredKillEvent &);
public:
    TESDeferredKillEvent(const NiPointer<TESObjectREFR> &ahActorDying, const NiPointer<TESObjectREFR> &ahActorKiller)
        : hActorDying(ahActorDying), hActorKiller(ahActorKiller) {}
private:
    TESDeferredKillEvent &operator=(const TESDeferredKillEvent &);
public:
    NiPointer<TESObjectREFR> hActorDying;
    NiPointer<TESObjectREFR> hActorKiller;
};

struct TESDeathEvent {
private:
    TESDeathEvent(const TESDeathEvent &);
public:
    TESDeathEvent(const NiPointer<TESObjectREFR> &ahActorDying, const NiPointer<TESObjectREFR> &ahActorKiller, bool abDead)
        : hActorDying(ahActorDying), hActorKiller(ahActorKiller), bDead(abDead) {}
private:
    TESDeathEvent &operator=(const TESDeathEvent &);
public:
    NiPointer<TESObjectREFR> hActorDying;
    NiPointer<TESObjectREFR> hActorKiller;
    bool bDead;
};

struct TESDestructionStageChangedEvent {
private:
    TESDestructionStageChangedEvent(const TESDestructionStageChangedEvent &);
public:
    TESDestructionStageChangedEvent(const NiPointer<TESObjectREFR> &ahObject, unsigned int auiStartingStage, unsigned int auiEndingStage)
        : hObject(ahObject), uiStartingStage(auiStartingStage), uiEndingStage(auiEndingStage) {}
private:
    TESDestructionStageChangedEvent &operator=(const TESDestructionStageChangedEvent &);
public:
    NiPointer<TESObjectREFR> hObject;
    unsigned int uiStartingStage;
    unsigned int uiEndingStage;
};

struct TESEnterBleedoutEvent {
private:
    TESEnterBleedoutEvent(const TESEnterBleedoutEvent &ahSubject);
public:
    TESEnterBleedoutEvent(const NiPointer<TESObjectREFR> &ahSubject) : hSubject(ahSubject) {}
private:
    TESEnterBleedoutEvent &operator=(const TESEnterBleedoutEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
};

struct TESEnterSneakingEvent {
private:
    TESEnterSneakingEvent(const TESEnterSneakingEvent &ahSubject);
public:
    TESEnterSneakingEvent(const NiPointer<TESObjectREFR> &ahSubject) : hSubject(ahSubject) {}
private:
    TESEnterSneakingEvent &operator=(const TESEnterSneakingEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
};

struct TESEquipEvent {
private:
    TESEquipEvent(const TESEquipEvent &);
public:
    TESEquipEvent(const NiPointer<TESObjectREFR> &ahActor, unsigned int auiBaseObjectFormID, unsigned short ausUniqueID,
                  unsigned int auiOriginalRefrFormID, bool abEquipped)
        : hActor(ahActor), uiBaseObjectFormID(auiBaseObjectFormID), uiOriginalRefrFormID(auiOriginalRefrFormID), usUniqueID(ausUniqueID),
          bEquipped(abEquipped) {}
private:
    TESEquipEvent &operator=(const TESEquipEvent &);
public:
    NiPointer<TESObjectREFR> hActor;
    unsigned int uiBaseObjectFormID;
    unsigned int uiOriginalRefrFormID;
    unsigned short usUniqueID;
    bool bEquipped;
};

struct TESFormDeleteEvent {
private:
    TESFormDeleteEvent(const TESFormDeleteEvent &auiFormID);
public:
    TESFormDeleteEvent(unsigned int auiFormID) : uiFormID(auiFormID) {}
private:
    TESFormDeleteEvent &operator=(const TESFormDeleteEvent &);
public:
    unsigned int uiFormID;
};

struct TESFormIDRemapEvent {
private:
    TESFormIDRemapEvent(const TESFormIDRemapEvent &);
public:
    TESFormIDRemapEvent(unsigned int auiOldID, unsigned int auiNewID) : uiOldID(auiOldID), uiNewID(auiNewID) {}
private:
    TESFormIDRemapEvent &operator=(const TESFormIDRemapEvent &);
public:
    unsigned int uiOldID;
    unsigned int uiNewID;
};

struct TESCommandModeCompleteCommandEvent {
private:
    TESCommandModeCompleteCommandEvent(const TESCommandModeCompleteCommandEvent &);
public:
    TESCommandModeCompleteCommandEvent(const NiPointer<TESObjectREFR> &ahSubject, const NiPointer<TESObjectREFR> &ahTarget,
                                       int aiCommandValue)
        : hSubject(ahSubject), hTarget(ahTarget), iCommand(aiCommandValue) {}
private:
    TESCommandModeCompleteCommandEvent &operator=(const TESCommandModeCompleteCommandEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
    NiPointer<TESObjectREFR> hTarget;
    int iCommand;
};

struct TESCommandModeEnterEvent {
private:
    TESCommandModeEnterEvent(const TESCommandModeEnterEvent &ahSubject);
public:
    TESCommandModeEnterEvent(const NiPointer<TESObjectREFR> &ahSubject) : hSubject(ahSubject) {}
private:
    TESCommandModeEnterEvent &operator=(const TESCommandModeEnterEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
};

struct TESCommandModeExitEvent {
private:
    TESCommandModeExitEvent(const TESCommandModeExitEvent &ahSubject);
public:
    TESCommandModeExitEvent(const NiPointer<TESObjectREFR> &ahSubject) : hSubject(ahSubject) {}
private:
    TESCommandModeExitEvent &operator=(const TESCommandModeExitEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
};

struct TESCommandModeGiveCommandEvent {
private:
    TESCommandModeGiveCommandEvent(const TESCommandModeGiveCommandEvent &);
public:
    TESCommandModeGiveCommandEvent(const NiPointer<TESObjectREFR> &ahSubject, const NiPointer<TESObjectREFR> &ahTarget, int aiCommandValue)
        : hSubject(ahSubject), hTarget(ahTarget), iCommand(aiCommandValue) {}
private:
    TESCommandModeGiveCommandEvent &operator=(const TESCommandModeGiveCommandEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
    NiPointer<TESObjectREFR> hTarget;
    int iCommand;
};

struct TESEscortWaitStartEvent {
private:
    TESEscortWaitStartEvent(const TESEscortWaitStartEvent &ahSubject);
public:
    TESEscortWaitStartEvent(const NiPointer<TESObjectREFR> &ahSubject) : hSubject(ahSubject) {}
private:
    TESEscortWaitStartEvent &operator=(const TESEscortWaitStartEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
};

struct TESEscortWaitStopEvent {
private:
    TESEscortWaitStopEvent(const TESEscortWaitStopEvent &ahSubject);
public:
    TESEscortWaitStopEvent(const NiPointer<TESObjectREFR> &ahSubject) : hSubject(ahSubject) {}
private:
    TESEscortWaitStopEvent &operator=(const TESEscortWaitStopEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
};

struct TESFurnitureEvent {
    enum FurnitureEventType {
        FURNITURE_EVENT_ENTER,
        FURNITURE_EVENT_EXIT,
        FURNITURE_EVENT_COUNT,
    };
private:
    TESFurnitureEvent(const TESFurnitureEvent &);
public:
    TESFurnitureEvent(const NiPointer<TESObjectREFR> &ahActor, const NiPointer<TESObjectREFR> &ahTarget,
                      TESFurnitureEvent::FurnitureEventType aeEventType)
        : hActor(ahActor), hTargetFurniture(ahTarget), eType(aeEventType) {}
private:
    TESFurnitureEvent &operator=(const TESFurnitureEvent &);
public:
    NiPointer<TESObjectREFR> hActor;
    NiPointer<TESObjectREFR> hTargetFurniture;
    TESFurnitureEvent::FurnitureEventType eType;
};

struct TESGrabReleaseEvent {
private:
    TESGrabReleaseEvent(const TESGrabReleaseEvent &);
public:
    TESGrabReleaseEvent(const NiPointer<TESObjectREFR> &apRef, bool abGrabbed) : pRef(apRef), bGrabbed(abGrabbed) {}
private:
    TESGrabReleaseEvent &operator=(const TESGrabReleaseEvent &);
public:
    NiPointer<TESObjectREFR> pRef;
    bool bGrabbed;
};

class TESHitEvent {
    TESHitEvent(const TESHitEvent &arHitData);
public:
    TESHitEvent(const HitData &arHitData) : HitData(arHitData), uiSourceFormID(0), uiProjectileFormID(0), bUsesHitData(true) {}
    TESHitEvent(const NiPointer<TESObjectREFR> &aspTarget, const NiPointer<TESObjectREFR> &aspCause, unsigned int auiSourceFormID,
                unsigned int auiProjectileFormID, const BSFixedString &arMaterial)
        : spTarget(aspTarget), spCause(aspCause), Material(arMaterial), uiSourceFormID(auiSourceFormID),
          uiProjectileFormID(auiProjectileFormID), bUsesHitData(false) {}
    TESObjectREFR *GetTarget() const;
    TESObjectREFR *GetCause() const;
    const BSFixedString &GetMaterial() const;
    unsigned int GetSourceFormID() const;
    unsigned int GetProjectileFormID() const;
    const HitData &QHitData() const { return HitData; }
    bool QUsesHitData() const { return bUsesHitData; }
    bool GetPowerAttack() const { return bUsesHitData && HitData.IsFlagSet(::HitData::HD_POWER_ATTACK); }
    bool GetSneakAttack() const { return bUsesHitData && HitData.IsFlagSet(::HitData::HD_SNEAK_ATTACK); }
    bool GetBashAttack() const {
        return bUsesHitData && HitData.IsFlagSet(static_cast< ::HitData::Flag>(::HitData::HD_BASH | ::HitData::HD_TIMED_BASH));
    }
    bool GetHitBlocked() const {
        return bUsesHitData && HitData.IsFlagSet(static_cast< ::HitData::Flag>(::HitData::HD_BLOCKED | ::HitData::HD_BLOCK_WITH_WEAPON));
    }
private:
    TESHitEvent &operator=(const TESHitEvent &);
    HitData HitData;
    NiPointer<TESObjectREFR> spTarget;
    NiPointer<TESObjectREFR> spCause;
    BSFixedString Material;
    unsigned int uiSourceFormID;
    unsigned int uiProjectileFormID;
    bool bUsesHitData;
};

struct TESInitScriptEvent {
private:
    TESInitScriptEvent(const TESInitScriptEvent &ahObjectInitialized);
public:
    TESInitScriptEvent(const NiPointer<TESObjectREFR> &ahObjectInitialized) : hObjectInitialized(ahObjectInitialized) {}
private:
    TESInitScriptEvent &operator=(const TESInitScriptEvent &);
public:
    NiPointer<TESObjectREFR> hObjectInitialized;
};

struct TESConsciousnessEvent {
private:
    TESConsciousnessEvent(const TESConsciousnessEvent &);
public:
    TESConsciousnessEvent(bool abUnconscious, const NiPointer<TESObjectREFR> &aspTarget)
        : spTarget(aspTarget), bUnconscious(abUnconscious) {}
private:
    TESConsciousnessEvent &operator=(const TESConsciousnessEvent &);
public:
    NiPointer<TESObjectREFR> spTarget;
    bool bUnconscious;
};

struct TESLimbCrippleEvent {
private:
    TESLimbCrippleEvent(const TESLimbCrippleEvent &);
public:
    TESLimbCrippleEvent(const ActorValueInfo &arActorValue, bool abCrippled, const NiPointer<TESObjectREFR> &aspTarget, bool abPartial)
        : spTarget(aspTarget), pActorValue(&arActorValue), bCrippled(abCrippled), bPartial(abPartial) {}
private:
    TESLimbCrippleEvent &operator=(const TESLimbCrippleEvent &);
public:
    NiPointer<TESObjectREFR> spTarget;
    const ActorValueInfo *pActorValue;
    bool bCrippled;
    bool bPartial;
};

struct TESLocationClearedEvent {
private:
    TESLocationClearedEvent(const TESLocationClearedEvent &apLoc);
public:
    TESLocationClearedEvent(const BGSLocation *apLoc) : pLoc(apLoc) {}
private:
    TESLocationClearedEvent &operator=(const TESLocationClearedEvent &);
public:
    const BGSLocation *pLoc;
};

struct TESLockChangedEvent {
private:
    TESLockChangedEvent(const TESLockChangedEvent &ahLockedObject);
public:
    TESLockChangedEvent(const NiPointer<TESObjectREFR> &ahLockedObject) : hLockedObject(ahLockedObject) {}
private:
    TESLockChangedEvent &operator=(const TESLockChangedEvent &);
public:
    NiPointer<TESObjectREFR> hLockedObject;
};

struct TESLoadGameEvent {
private:
    TESLoadGameEvent(const TESLoadGameEvent &);
public:
    TESLoadGameEvent() {}
private:
    TESLoadGameEvent &operator=(const TESLoadGameEvent &);
};

struct TESMagicEffectApplyEvent {
private:
    TESMagicEffectApplyEvent(const TESMagicEffectApplyEvent &);
public:
    TESMagicEffectApplyEvent(const NiPointer<TESObjectREFR> &ahTarget, const NiPointer<TESObjectREFR> &ahCaster,
                             unsigned int auiMagicEffectFormID)
        : hTarget(ahTarget), hCaster(ahCaster), uiMagicEffectFormID(auiMagicEffectFormID) {}
private:
    TESMagicEffectApplyEvent &operator=(const TESMagicEffectApplyEvent &);
public:
    NiPointer<TESObjectREFR> hTarget;
    NiPointer<TESObjectREFR> hCaster;
    unsigned int uiMagicEffectFormID;
};

struct TESMagicWardHitEvent {
private:
    TESMagicWardHitEvent(const TESMagicWardHitEvent &);
public:
    TESMagicWardHitEvent(const NiPointer<TESObjectREFR> &aspTarget, const NiPointer<TESObjectREFR> &aspCaster, unsigned int auiSpellFormID,
                         unsigned int auiStatus)
        : spTarget(aspTarget), spCaster(aspCaster), uiSpellFormID(auiSpellFormID), uiStatus(auiStatus) {}
private:
    TESMagicWardHitEvent &operator=(const TESMagicWardHitEvent &);
public:
    NiPointer<TESObjectREFR> spTarget;
    NiPointer<TESObjectREFR> spCaster;
    unsigned int uiSpellFormID;
    unsigned int uiStatus;
};

struct TESObjectLoadedEvent {
private:
    TESObjectLoadedEvent(const TESObjectLoadedEvent &);
public:
    TESObjectLoadedEvent(unsigned int auiFormID, bool abLoaded) : uiFormID(auiFormID), bLoaded(abLoaded) {}
private:
    TESObjectLoadedEvent &operator=(const TESObjectLoadedEvent &);
public:
    unsigned int uiFormID;
    bool bLoaded;
};

struct TESObjectREFRTranslationEvent {
    enum REFR_TRANSLATION_EVENT_TYPE {
        REFR_TRANSLATION_FAIL,
        REFR_TRANSLATION_SUCCESS,
        REFR_TRANSLATION_ALMOST_DONE,
    };
private:
    TESObjectREFRTranslationEvent(const TESObjectREFRTranslationEvent &);
public:
    TESObjectREFRTranslationEvent(const NiPointer<TESObjectREFR> &aspRef, TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE aeType)
        : spRef(aspRef), eType(aeType) {}
private:
    const TESObjectREFRTranslationEvent &operator=(const TESObjectREFRTranslationEvent &);
public:
    NiPointer<TESObjectREFR> spRef;
    TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE eType;
};

struct TESOpenCloseEvent {
private:
    TESOpenCloseEvent(const TESOpenCloseEvent &);
public:
    TESOpenCloseEvent(const NiPointer<TESObjectREFR> &apRef, const NiPointer<TESObjectREFR> &apActiveRef, bool abOpened)
        : pRef(apRef), pActiveRef(apActiveRef), bOpened(abOpened) {}
private:
    TESOpenCloseEvent &operator=(const TESOpenCloseEvent &);
public:
    NiPointer<TESObjectREFR> pRef;
    NiPointer<TESObjectREFR> pActiveRef;
    bool bOpened;
};

struct TESPackageEvent {
    enum PackageEventType {
        PACKAGE_BEGIN,
        PACKAGE_END,
        PACKAGE_CHANGE,
    };
private:
    TESPackageEvent(const TESPackageEvent &);
public:
    TESPackageEvent(unsigned int auiPackageFormID, const NiPointer<TESObjectREFR> &ahActorRef,
                    TESPackageEvent::PackageEventType aeEventType)
        : hActorRef(ahActorRef), uiPackageFormID(auiPackageFormID), eType(aeEventType) {}
private:
    TESPackageEvent &operator=(const TESPackageEvent &);
public:
    NiPointer<TESObjectREFR> hActorRef;
    unsigned int uiPackageFormID;
    TESPackageEvent::PackageEventType eType;
};

struct TESPerkEntryRunEvent {
private:
    TESPerkEntryRunEvent(const TESPerkEntryRunEvent &);
public:
    TESPerkEntryRunEvent(unsigned int auiPerkFormID, unsigned short ausPerkEntryID, const NiPointer<TESObjectREFR> &apTargetRef,
                         const NiPointer<TESObjectREFR> &apPerkOwner)
        : pTargetRef(apTargetRef), pPerkOwner(apPerkOwner), uiPerkFormID(auiPerkFormID), usPerkEntryID(ausPerkEntryID) {}
private:
    TESPerkEntryRunEvent &operator=(const TESPerkEntryRunEvent &);
public:
    NiPointer<TESObjectREFR> pTargetRef;
    NiPointer<TESObjectREFR> pPerkOwner;
    unsigned int uiPerkFormID;
    unsigned short usPerkEntryID;
};

struct TESPickpocketFailedEvent {
private:
    TESPickpocketFailedEvent(const TESPickpocketFailedEvent &aspVictimRef);
public:
    TESPickpocketFailedEvent(const NiPointer<TESObjectREFR> &aspVictimRef) : spVictimRef(aspVictimRef) {}
private:
    TESPickpocketFailedEvent &operator=(const TESPickpocketFailedEvent &);
public:
    NiPointer<TESObjectREFR> spVictimRef;
};

struct TESQuestInitEvent {
private:
    TESQuestInitEvent(const TESQuestInitEvent &auiQuestFormID);
public:
    TESQuestInitEvent(unsigned int auiQuestFormID) : uiQuestFormID(auiQuestFormID) {}
private:
    TESQuestInitEvent &operator=(const TESQuestInitEvent &);
public:
    unsigned int uiQuestFormID;
};

struct TESQuestStageEvent {
private:
    TESQuestStageEvent(const TESQuestStageEvent &);
public:
    TESQuestStageEvent(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID,
                       const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback)
        : pCallback(apCallback), uiQuestFormID(auiQuestFormID), usStageID(ausStageID), ucItemID(aucItemID) {}
private:
    TESQuestStageEvent &operator=(const TESQuestStageEvent &);
public:
    BSTSmartPointer<REFREventCallbacks::IEventCallback> pCallback;
    unsigned int uiQuestFormID;
    unsigned short usStageID;
    unsigned char ucItemID;
};

struct TESQuestStageItemDoneEvent {
private:
    TESQuestStageItemDoneEvent(const TESQuestStageItemDoneEvent &);
public:
    TESQuestStageItemDoneEvent(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID)
        : uiQuestFormID(auiQuestFormID), usStageID(ausStageID), ucItemID(aucItemID) {}
private:
    TESQuestStageItemDoneEvent &operator=(const TESQuestStageItemDoneEvent &);
public:
    unsigned int uiQuestFormID;
    unsigned short usStageID;
    unsigned char ucItemID;
};

struct TESQuestStartStopEvent {
private:
    TESQuestStartStopEvent(const TESQuestStartStopEvent &);
public:
    TESQuestStartStopEvent(unsigned int auiQuestFormID, bool abQuestStarted, bool abQuestFailed)
        : uiQuestFormID(auiQuestFormID), bQuestStarted(abQuestStarted), bQuestFailed(abQuestFailed) {}
private:
    TESQuestStartStopEvent &operator=(const TESQuestStartStopEvent &);
public:
    unsigned int uiQuestFormID;
    bool bQuestStarted;
    bool bQuestFailed;
};

struct TESResolveNPCTemplatesEvent {
private:
    TESResolveNPCTemplatesEvent(const TESResolveNPCTemplatesEvent &auiNPCFormID);
public:
    TESResolveNPCTemplatesEvent(unsigned int auiNPCFormID) : uiNPCFormID(auiNPCFormID) {}
private:
    TESResolveNPCTemplatesEvent &operator=(const TESResolveNPCTemplatesEvent &);
public:
    unsigned int uiNPCFormID;
};

struct TESResetEvent {
private:
    TESResetEvent(const TESResetEvent &ahObject);
public:
    TESResetEvent(const NiPointer<TESObjectREFR> &ahObject) : hObject(ahObject) {}
private:
    TESResetEvent &operator=(const TESResetEvent &);
public:
    NiPointer<TESObjectREFR> hObject;
};

struct TESSceneEvent {
    enum SceneEventType {
        SCENE_BEGIN,
        SCENE_END,
    };
private:
    TESSceneEvent(const TESSceneEvent &);
public:
    TESSceneEvent(unsigned int auiSceneFormID, TESSceneEvent::SceneEventType aeEventType, unsigned short ausQuestStageID,
                  const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback)
        : uiSceneFormID(auiSceneFormID), eType(aeEventType), usQuestStageID(ausQuestStageID), pCallback(apCallback) {}
private:
    TESSceneEvent &operator=(const TESSceneEvent &);
public:
    unsigned int uiSceneFormID;
    TESSceneEvent::SceneEventType eType;
    unsigned short usQuestStageID;
    BSTSmartPointer<REFREventCallbacks::IEventCallback> pCallback;
};

struct TESSceneActionEvent {
private:
    TESSceneActionEvent(const TESSceneActionEvent &);
public:
    TESSceneActionEvent(unsigned int auiSceneFormID, unsigned int auiActionID, unsigned int auiQuestFormID, unsigned int auiRefAliasID,
                        unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback)
        : uiSceneFormID(auiSceneFormID), uiActionID(auiActionID), uiQuestFormID(auiQuestFormID), uiRefAliasID(auiRefAliasID),
          usQuestStageID(ausQuestStageID), pCallback(apCallback) {}
private:
    TESSceneActionEvent &operator=(const TESSceneActionEvent &);
public:
    unsigned int uiSceneFormID;
    unsigned int uiActionID;
    unsigned int uiQuestFormID;
    unsigned int uiRefAliasID;
    unsigned short usQuestStageID;
    BSTSmartPointer<REFREventCallbacks::IEventCallback> pCallback;
};

struct TESScenePhaseEvent {
    enum ScenePhaseEventType {
        PHASE_BEGIN,
        PHASE_END,
    };
private:
    TESScenePhaseEvent(const TESScenePhaseEvent &);
public:
    TESScenePhaseEvent(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, TESScenePhaseEvent::ScenePhaseEventType aeEventType,
                       unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback)
        : uiSceneFormID(auiSceneFormID), uiPhaseIndex(auiPhaseIndex), eType(aeEventType), usQuestStageID(ausQuestStageID),
          pCallback(apCallback) {}
private:
    TESScenePhaseEvent &operator=(const TESScenePhaseEvent &);
public:
    unsigned int uiSceneFormID;
    unsigned int uiPhaseIndex;
    TESScenePhaseEvent::ScenePhaseEventType eType;
    unsigned short usQuestStageID;
    BSTSmartPointer<REFREventCallbacks::IEventCallback> pCallback;
};

struct TESSellEvent {
private:
    TESSellEvent(const TESSellEvent &);
public:
    TESSellEvent(const NiPointer<TESObjectREFR> &ahSellerActor, unsigned int auiBuyerID, unsigned short ausUniqueID)
        : hSellerActor(ahSellerActor), uiBuyerID(auiBuyerID), usUniqueID(ausUniqueID) {}
private:
    TESSellEvent &operator=(const TESSellEvent &);
public:
    NiPointer<TESObjectREFR> hSellerActor;
    unsigned int uiBuyerID;
    unsigned short usUniqueID;
};

struct TESSleepStopEvent {
private:
    TESSleepStopEvent(const TESSleepStopEvent &);
public:
    TESSleepStopEvent(bool abInterrupted, const NiPointer<TESObjectREFR> ahBed) : bInterrupted(abInterrupted), hBed(ahBed) {}
private:
    TESSleepStopEvent &operator=(const TESSleepStopEvent &);
public:
    bool bInterrupted;
    NiPointer<TESObjectREFR> hBed;
};

struct TESSleepStartEvent {
private:
    TESSleepStartEvent(const TESSleepStartEvent &);
public:
    TESSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR> ahBed)
        : fStartTime(afStartTime), fDesiredEndTime(afDesiredEndTime), hBed(ahBed) {}
private:
    TESSleepStartEvent &operator=(const TESSleepStartEvent &);
public:
    float fStartTime;
    float fDesiredEndTime;
    NiPointer<TESObjectREFR> hBed;
};

struct TESSpellCastEvent {
private:
    TESSpellCastEvent(const TESSpellCastEvent &);
public:
    TESSpellCastEvent(const NiPointer<TESObjectREFR> &ahCaster, unsigned int auiSpellFormID)
        : hCaster(ahCaster), uiSpellFormID(auiSpellFormID) {}
private:
    TESSpellCastEvent &operator=(const TESSpellCastEvent &);
public:
    NiPointer<TESObjectREFR> hCaster;
    unsigned int uiSpellFormID;
};

struct TESTopicInfoEvent {
    enum TopicInfoEventType {
        TOPIC_BEGIN,
        TOPIC_END,
    };
private:
    TESTopicInfoEvent(const TESTopicInfoEvent &);
public:
    TESTopicInfoEvent(unsigned int auiTopicInfoFormID, const NiPointer<TESObjectREFR> &ahSpeakerRef,
                      TESTopicInfoEvent::TopicInfoEventType aeEventType, unsigned short ausStage,
                      const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback)
        : hSpeakerRef(ahSpeakerRef), pCallback(apCallback), uiTopicInfoFormID(auiTopicInfoFormID), eType(aeEventType), usStage(ausStage) {}
private:
    TESTopicInfoEvent &operator=(const TESTopicInfoEvent &);
public:
    NiPointer<TESObjectREFR> hSpeakerRef;
    BSTSmartPointer<REFREventCallbacks::IEventCallback> pCallback;
    unsigned int uiTopicInfoFormID;
    TESTopicInfoEvent::TopicInfoEventType eType;
    unsigned short usStage;
};

struct TESTrackedStatsEvent {
private:
    TESTrackedStatsEvent(const TESTrackedStatsEvent &);
public:
    TESTrackedStatsEvent(const BSFixedString &arStat, int aiValue) : sStat(arStat), iValue(aiValue) {}
private:
    TESTrackedStatsEvent &operator=(const TESTrackedStatsEvent &);
public:
    BSFixedString sStat;
    int iValue;
};

struct TESTriggerEvent {
private:
    TESTriggerEvent(const TESTriggerEvent &);
public:
    TESTriggerEvent(const NiPointer<TESObjectREFR> &ahTrigger, const NiPointer<TESObjectREFR> &ahActionRef)
        : hTrigger(ahTrigger), hActionRef(ahActionRef) {}
private:
    TESTriggerEvent &operator=(const TESTriggerEvent &);
public:
    NiPointer<TESObjectREFR> hTrigger;
    NiPointer<TESObjectREFR> hActionRef;
};

struct TESTrapHitEvent : public TESTriggerEvent {
    enum TrapHitEventType {
        TRAP_HIT_START,
        TRAP_HIT_END,
        TRAP_HIT,
    };
private:
    TESTrapHitEvent(const TESTrapHitEvent &);
public:
    TESTrapHitEvent(TESTrapHitEvent::TrapHitEventType aeEventType, const NiPointer<TESObjectREFR> &ahTrap,
                    const NiPointer<TESObjectREFR> &ahActionRef, const hkVector4f &arTrapVelocity, const hkVector4f &arTrapLocation,
                    unsigned int aeMaterial, bool abInitialHit, hknpMotionPropertiesId::Preset aeMotionType)
        : TESTriggerEvent(ahTrap, ahActionRef), eEventType(aeEventType), trapVelocity(arTrapVelocity), trapLocation(arTrapLocation),
          eMaterial(aeMaterial), eMotionType(aeMotionType), bInitialHit(abInitialHit) {}
private:
    TESTrapHitEvent &operator=(const TESTrapHitEvent &);
public:
    TESTrapHitEvent::TrapHitEventType eEventType;
    hkVector4f trapVelocity;
    hkVector4f trapLocation;
    unsigned int eMaterial;
    hknpMotionPropertiesId::Preset eMotionType;
    bool bInitialHit;
};

struct TESTriggerEnterEvent {
private:
    TESTriggerEnterEvent(const TESTriggerEnterEvent &);
public:
    TESTriggerEnterEvent(const NiPointer<TESObjectREFR> &ahTrigger, const NiPointer<TESObjectREFR> &ahActionRef)
        : hTrigger(ahTrigger), hActionRef(ahActionRef) {}
private:
    TESTriggerEnterEvent &operator=(const TESTriggerEnterEvent &);
public:
    NiPointer<TESObjectREFR> hTrigger;
    NiPointer<TESObjectREFR> hActionRef;
};

struct TESTriggerLeaveEvent {
private:
    TESTriggerLeaveEvent(const TESTriggerLeaveEvent &);
public:
    TESTriggerLeaveEvent(const NiPointer<TESObjectREFR> &ahTrigger, const NiPointer<TESObjectREFR> &ahActionRef)
        : hTrigger(ahTrigger), hActionRef(ahActionRef) {}
private:
    TESTriggerLeaveEvent &operator=(const TESTriggerLeaveEvent &);
public:
    NiPointer<TESObjectREFR> hTrigger;
    NiPointer<TESObjectREFR> hActionRef;
};

struct TESUniqueIDChangeEvent {
private:
    TESUniqueIDChangeEvent(const TESUniqueIDChangeEvent &);
public:
    TESUniqueIDChangeEvent(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID,
                           unsigned int auiNewBaseID, unsigned int auiObjectID)
        : uiOldBaseID(auiOldBaseID), uiNewBaseID(auiNewBaseID), uiObjectID(auiObjectID), usOldUniqueID(ausOldUniqueID),
          usNewUniqueID(ausNewUniqueID) {}
private:
    TESUniqueIDChangeEvent &operator=(const TESUniqueIDChangeEvent &);
public:
    static const unsigned short usInvalidUniqueID_C = 0;
    unsigned int uiOldBaseID;
    unsigned int uiNewBaseID;
    unsigned int uiObjectID;
    unsigned short usOldUniqueID;
    unsigned short usNewUniqueID;
};

struct TESWaitStartEvent {
private:
    TESWaitStartEvent(const TESWaitStartEvent &);
public:
    TESWaitStartEvent(float afStartTime, float afDesiredEndTime) : fStartTime(afStartTime), fDesiredEndTime(afDesiredEndTime) {}
private:
    TESWaitStartEvent &operator=(const TESWaitStartEvent &);
public:
    float fStartTime;
    float fDesiredEndTime;
};

struct TESWaitStopEvent {
private:
    TESWaitStopEvent(const TESWaitStopEvent &abInterrupted);
public:
    TESWaitStopEvent(bool abInterrupted) : bInterrupted(abInterrupted) {}
private:
    TESWaitStopEvent &operator=(const TESWaitStopEvent &);
public:
    bool bInterrupted;
};

struct TESSwitchRaceCompleteEvent {
private:
    TESSwitchRaceCompleteEvent(const TESSwitchRaceCompleteEvent &ahSubject);
public:
    TESSwitchRaceCompleteEvent(const NiPointer<TESObjectREFR> &ahSubject) : hSubject(ahSubject) {}
private:
    TESSwitchRaceCompleteEvent &operator=(const TESSwitchRaceCompleteEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;
};

struct TESPickNewIdleEvent {
private:
    TESPickNewIdleEvent(const TESPickNewIdleEvent &aspSubject);
public:
    TESPickNewIdleEvent(const NiPointer<TESObjectREFR> &aspSubject) : spSubject(aspSubject) {}
private:
    TESPickNewIdleEvent &operator=(const TESPickNewIdleEvent &);
public:
    NiPointer<TESObjectREFR> spSubject;
};

struct TESOnPCDialogueTargetEvent {
private:
    TESOnPCDialogueTargetEvent(const TESOnPCDialogueTargetEvent &ahRef);
public:
    TESOnPCDialogueTargetEvent(const NiPointer<TESObjectREFR> &ahRef) : hRef(ahRef) {}
private:
    TESOnPCDialogueTargetEvent &operator=(const TESOnPCDialogueTargetEvent &);
public:
    NiPointer<TESObjectREFR> hRef;
};

struct BGSLocationLoadedEvent {
private:
    BGSLocationLoadedEvent(const BGSLocationLoadedEvent &arLocation);
public:
    BGSLocationLoadedEvent(BGSLocation &arLocation) : pLocation(&arLocation) {}
private:
    BGSLocationLoadedEvent &operator=(const BGSLocationLoadedEvent &);
public:
    BGSLocation *pLocation;
};

struct BGSRadiationDamageEvent {
private:
    BGSRadiationDamageEvent(const BGSRadiationDamageEvent &);
public:
    BGSRadiationDamageEvent(const NiPointer<TESObjectREFR> &ahRef, bool abIngested) : hRef(ahRef), bIngested(abIngested) {}
private:
    BGSRadiationDamageEvent &operator=(const BGSRadiationDamageEvent &);
public:
    NiPointer<TESObjectREFR> hRef;
    bool bIngested;
};

struct BGSOnPlayerHealTeammateEvent {
private:
    BGSOnPlayerHealTeammateEvent(const BGSOnPlayerHealTeammateEvent &ahRef);
public:
    BGSOnPlayerHealTeammateEvent(const NiPointer<TESObjectREFR> &ahRef) : hRef(ahRef) {}
private:
    BGSOnPlayerHealTeammateEvent &operator=(const BGSOnPlayerHealTeammateEvent &);
public:
    NiPointer<TESObjectREFR> hRef;
};

struct BGSOnPlayerCompanionDismiss {
private:
    BGSOnPlayerCompanionDismiss(const BGSOnPlayerCompanionDismiss &ahRef);
public:
    BGSOnPlayerCompanionDismiss(const NiPointer<TESObjectREFR> &ahRef) : hRef(ahRef) {}
private:
    BGSOnPlayerCompanionDismiss &operator=(const BGSOnPlayerCompanionDismiss &);
public:
    NiPointer<TESObjectREFR> hRef;
};

struct BGSOnPlayerFallLongDistances {
private:
    BGSOnPlayerFallLongDistances(const BGSOnPlayerFallLongDistances &afDamage);
public:
    BGSOnPlayerFallLongDistances(float afDamage) : fDamage(afDamage) {}
private:
    BGSOnPlayerFallLongDistances &operator=(const BGSOnPlayerFallLongDistances &);
public:
    float fDamage;
};

struct BGSOnPlayerModArmorWeaponEvent {
private:
    BGSOnPlayerModArmorWeaponEvent(const BGSOnPlayerModArmorWeaponEvent &);
public:
    BGSOnPlayerModArmorWeaponEvent(TESBoundObject *apObject, BGSMod::Attachment::Mod *apModObject)
        : pObject(apObject), pModObject(apModObject) {}
private:
    BGSOnPlayerModArmorWeaponEvent &operator=(const BGSOnPlayerModArmorWeaponEvent &);
public:
    TESBoundObject *pObject;
    BGSMod::Attachment::Mod *pModObject;
};

struct BGSOnPlayerCreateRobotEvent {
private:
    BGSOnPlayerCreateRobotEvent(const BGSOnPlayerCreateRobotEvent &aspRobot);
public:
    BGSOnPlayerCreateRobotEvent(const NiPointer<TESObjectREFR> &aspRobot) : spRobot(aspRobot) {}
private:
    BGSOnPlayerCreateRobotEvent &operator=(const BGSOnPlayerCreateRobotEvent &);
public:
    NiPointer<TESObjectREFR> spRobot;
};

struct BGSOnPlayerModRobotEvent {
private:
    BGSOnPlayerModRobotEvent(const BGSOnPlayerModRobotEvent &);
public:
    BGSOnPlayerModRobotEvent(const NiPointer<TESObjectREFR> &aspRobot, BGSMod::Attachment::Mod *apModObject)
        : spRobot(aspRobot), pModObject(apModObject) {}
private:
    BGSOnPlayerModRobotEvent &operator=(const BGSOnPlayerModRobotEvent &);
public:
    NiPointer<TESObjectREFR> spRobot;
    BGSMod::Attachment::Mod *pModObject;
};

struct BGSOnPlayerFireWeaponEvent {
private:
    BGSOnPlayerFireWeaponEvent(const BGSOnPlayerFireWeaponEvent &apObject);
public:
    BGSOnPlayerFireWeaponEvent(TESBoundObject *apObject) : pObject(apObject) {}
private:
    BGSOnPlayerFireWeaponEvent &operator=(const BGSOnPlayerFireWeaponEvent &);
public:
    TESBoundObject *pObject;
};

struct BGSOnPlayerSwimmingEvent {
private:
    BGSOnPlayerSwimmingEvent(const BGSOnPlayerSwimmingEvent &);
public:
    BGSOnPlayerSwimmingEvent() {}
private:
    BGSOnPlayerSwimmingEvent &operator=(const BGSOnPlayerSwimmingEvent &);
};

struct BGSOnPlayerEnterVertibirdEvent {
private:
    BGSOnPlayerEnterVertibirdEvent(const BGSOnPlayerEnterVertibirdEvent &ahRef);
public:
    BGSOnPlayerEnterVertibirdEvent(const NiPointer<TESObjectREFR> &ahRef) : hRef(ahRef) {}
private:
    BGSOnPlayerEnterVertibirdEvent &operator=(const BGSOnPlayerEnterVertibirdEvent &);
public:
    NiPointer<TESObjectREFR> hRef;
};

struct BGSOnPlayerUseWorkBenchEvent {
private:
    BGSOnPlayerUseWorkBenchEvent(const BGSOnPlayerUseWorkBenchEvent &ahRef);
public:
    BGSOnPlayerUseWorkBenchEvent(const NiPointer<TESObjectREFR> &ahRef) : hRef(ahRef) {}
private:
    BGSOnPlayerUseWorkBenchEvent &operator=(const BGSOnPlayerUseWorkBenchEvent &);
public:
    NiPointer<TESObjectREFR> hRef;
};

struct BGSOnSpeechChallengeAvailable {
private:
    BGSOnSpeechChallengeAvailable(const BGSOnSpeechChallengeAvailable &ahRef);
public:
    BGSOnSpeechChallengeAvailable(const NiPointer<TESObjectREFR> &ahRef) : hRef(ahRef) {}
private:
    BGSOnSpeechChallengeAvailable &operator=(const BGSOnSpeechChallengeAvailable &);
public:
    NiPointer<TESObjectREFR> hRef;
};

struct WorkshopNPCTransferEvent {
private:
    WorkshopNPCTransferEvent(const WorkshopNPCTransferEvent &);
public:
    WorkshopNPCTransferEvent(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &aspWNPCRef,
                             const BGSLocation *apLocation, const BGSKeyword *apActionKW)
        : spWNPCRef(aspWNPCRef), pLocation(apLocation), pActionKW(apActionKW) {}
private:
    WorkshopNPCTransferEvent &operator=(const WorkshopNPCTransferEvent &);
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spWNPCRef;
    const BGSLocation *pLocation;
    const BGSKeyword *pActionKW;
};

namespace TESObjectREFR_Events {

void RegisterForActivate(BSTEventSink<TESActivateEvent> *apSink);
void RegisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent> *apSink);
void RegisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent> *apSink);
void RegisterForBookRead(BSTEventSink<TESBookReadEvent> *apSink);
void RegisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent> *apSink);
void RegisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent> *apSink);
void RegisterForCellReadyToApplyDecals(BSTEventSink<TESCellReadyToApplyDecalsEvent> *apSink);
void RegisterForCombat(BSTEventSink<TESCombatEvent> *apSink);
void RegisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent> *apSink);
void RegisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent> *apSink);
void RegisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent> *apSink);
void RegisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent> *apSink);
void RegisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent> *apSink);
void RegisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *apSink);
void RegisterForDeath(BSTEventSink<TESDeathEvent> *apSink);
void RegisterForDeferredKill(BSTEventSink<TESDeferredKillEvent> *apSink);
void RegisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent> *apSink);
void RegisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent> *apSink);
void RegisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent> *apSink);
void RegisterForEquip(BSTEventSink<TESEquipEvent> *apSink);
void RegisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent> *apSink);
void RegisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent> *apSink);
void RegisterForEventProcessed(BSTEventSink<BGSEventProcessedEvent> *apSink);
void RegisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent> *apSink);
void RegisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *apSink);
void RegisterForFormIDRemap(BSTEventSink<TESFormIDRemapEvent> *apSink);
void RegisterForFurniture(BSTEventSink<TESFurnitureEvent> *apSink);
void RegisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent> *apSink);
void RegisterForHit(BSTEventSink<TESHitEvent> *apSink);
void RegisterForHolotapeChatter(BSTEventSink<HolotapeChatterEvent> *apSink);
void RegisterForHolotapePlay(BSTEventSink<HolotapePlayEvent> *apSink);
void RegisterForInitScript(BSTEventSink<TESInitScriptEvent> *apSink);
void RegisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent> *apSink);
void RegisterForLoadGame(BSTEventSink<TESLoadGameEvent> *apSink);
void RegisterForLocationCleared(BSTEventSink<TESLocationClearedEvent> *apSink);
void RegisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent> *apSink);
void RegisterForLockChanged(BSTEventSink<TESLockChangedEvent> *apSink);
void RegisterForMagicEffectApply(BSTEventSink<TESMagicEffectApplyEvent> *apSink);
void RegisterForMagicWardHit(BSTEventSink<TESMagicWardHitEvent> *apSink);
void RegisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent> *apSink);
void RegisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent> *apSink);
void RegisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss> *apSink);
void RegisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent> *apSink);
void RegisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent> *apSink);
void RegisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances> *apSink);
void RegisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent> *apSink);
void RegisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent> *apSink);
void RegisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent> *apSink);
void RegisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent> *apSink);
void RegisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent> *apSink);
void RegisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent> *apSink);
void RegisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable> *apSink);
void RegisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent> *apSink);
void RegisterForPackage(BSTEventSink<TESPackageEvent> *apSink);
void RegisterForPerkEntryRun(BSTEventSink<TESPerkEntryRunEvent> *apSink);
void RegisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *apSink);
void RegisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent> *apSink);
void RegisterForQuestInit(BSTEventSink<TESQuestInitEvent> *apSink);
void RegisterForQuestStage(BSTEventSink<TESQuestStageEvent> *apSink);
void RegisterForQuestStageItemDone(BSTEventSink<TESQuestStageItemDoneEvent> *apSink);
void RegisterForQuestStartStop(BSTEventSink<TESQuestStartStopEvent> *apSink);
void RegisterForRadiationDamage(BSTEventSink<BGSRadiationDamageEvent> *apSink);
void RegisterForReset(BSTEventSink<TESResetEvent> *apSink);
void RegisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *apSink);
void RegisterForScene(BSTEventSink<TESSceneEvent> *apSink);
void RegisterForSceneAction(BSTEventSink<TESSceneActionEvent> *apSink);
void RegisterForScenePhase(BSTEventSink<TESScenePhaseEvent> *apSink);
void RegisterForSellEvent(BSTEventSink<TESSellEvent> *apSink);
void RegisterForSleepStartEvent(BSTEventSink<TESSleepStartEvent> *apSink);
void RegisterForSleepStopEvent(BSTEventSink<TESSleepStopEvent> *apSink);
void RegisterForSpellCast(BSTEventSink<TESSpellCastEvent> *apSink);
void RegisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent> *apSink);
void RegisterForTerminalMenuItemRun(BSTEventSink<TerminalMenuItemRunEvent> *apSink);
void RegisterForTopicInfo(BSTEventSink<TESTopicInfoEvent> *apSink);
void RegisterForTrackedStatsEvent(BSTEventSink<TESTrackedStatsEvent> *apSink);
void RegisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent> *apSink);
void RegisterForTrapHit(BSTEventSink<TESTrapHitEvent> *apSink);
void RegisterForTrigger(BSTEventSink<TESTriggerEvent> *apSink);
void RegisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent> *apSink);
void RegisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent> *apSink);
void RegisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *apSink);
void RegisterForWaitStartEvent(BSTEventSink<TESWaitStartEvent> *apSink);
void RegisterForWaitStopEvent(BSTEventSink<TESWaitStopEvent> *apSink);
void RegisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent> *apSink);
void UnregisterForActivate(BSTEventSink<TESActivateEvent> *apSink);
void UnregisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent> *apSink);
void UnregisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent> *apSink);
void UnregisterForBookRead(BSTEventSink<TESBookReadEvent> *apSink);
void UnregisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent> *apSink);
void UnregisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent> *apSink);
void UnregisterForCellReadyToApplyDecals(BSTEventSink<TESCellReadyToApplyDecalsEvent> *apSink);
void UnregisterForCombat(BSTEventSink<TESCombatEvent> *apSink);
void UnregisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent> *apSink);
void UnregisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent> *apSink);
void UnregisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent> *apSink);
void UnregisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent> *apSink);
void UnregisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent> *apSink);
void UnregisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *apSink);
void UnregisterForDeath(BSTEventSink<TESDeathEvent> *apSink);
void UnregisterForDeferredKill(BSTEventSink<TESDeferredKillEvent> *apSink);
void UnregisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent> *apSink);
void UnregisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent> *apSink);
void UnregisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent> *apSink);
void UnregisterForEquip(BSTEventSink<TESEquipEvent> *apSink);
void UnregisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent> *apSink);
void UnregisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent> *apSink);
void UnregisterForEventProcessed(BSTEventSink<BGSEventProcessedEvent> *apSink);
void UnregisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent> *apSink);
void UnregisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *apSink);
void UnregisterForFormIDRemap(BSTEventSink<TESFormIDRemapEvent> *apSink);
void UnregisterForFurniture(BSTEventSink<TESFurnitureEvent> *apSink);
void UnregisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent> *apSink);
void UnregisterForHit(BSTEventSink<TESHitEvent> *apSink);
void UnregisterForHolotapeChatter(BSTEventSink<HolotapeChatterEvent> *apSink);
void UnregisterForHolotapePlay(BSTEventSink<HolotapePlayEvent> *apSink);
void UnregisterForInitScript(BSTEventSink<TESInitScriptEvent> *apSink);
void UnregisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent> *apSink);
void UnregisterForLoadGame(BSTEventSink<TESLoadGameEvent> *apSink);
void UnregisterForLocationCleared(BSTEventSink<TESLocationClearedEvent> *apSink);
void UnregisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent> *apSink);
void UnregisterForLockChanged(BSTEventSink<TESLockChangedEvent> *apSink);
void UnregisterForMagicEffectApply(BSTEventSink<TESMagicEffectApplyEvent> *apSink);
void UnregisterForMagicWardHit(BSTEventSink<TESMagicWardHitEvent> *apSink);
void UnregisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent> *apSink);
void UnregisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent> *apSink);
void UnregisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss> *apSink);
void UnregisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent> *apSink);
void UnregisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent> *apSink);
void UnregisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances> *apSink);
void UnregisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent> *apSink);
void UnregisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent> *apSink);
void UnregisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent> *apSink);
void UnregisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent> *apSink);
void UnregisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent> *apSink);
void UnregisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent> *apSink);
void UnregisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable> *apSink);
void UnregisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent> *apSink);
void UnregisterForPackage(BSTEventSink<TESPackageEvent> *apSink);
void UnregisterForPerkEntryRun(BSTEventSink<TESPerkEntryRunEvent> *apSink);
void UnregisterForPickNewIdleEvent(BSTEventSink<TESPickNewIdleEvent> *apSink);
void UnregisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent> *apSink);
void UnregisterForQuestInit(BSTEventSink<TESQuestInitEvent> *apSink);
void UnregisterForQuestStage(BSTEventSink<TESQuestStageEvent> *apSink);
void UnregisterForQuestStageItemDone(BSTEventSink<TESQuestStageItemDoneEvent> *apSink);
void UnregisterForQuestStartStop(BSTEventSink<TESQuestStartStopEvent> *apSink);
void UnregisterForRadiationDamage(BSTEventSink<BGSRadiationDamageEvent> *apSink);
void UnregisterForReset(BSTEventSink<TESResetEvent> *apSink);
void UnregisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *apSink);
void UnregisterForScene(BSTEventSink<TESSceneEvent> *apSink);
void UnregisterForSceneAction(BSTEventSink<TESSceneActionEvent> *apSink);
void UnregisterForScenePhase(BSTEventSink<TESScenePhaseEvent> *apSink);
void UnregisterForSellEvent(BSTEventSink<TESSellEvent> *apSink);
void UnregisterForSleepStartEvent(BSTEventSink<TESSleepStartEvent> *apSink);
void UnregisterForSleepStopEvent(BSTEventSink<TESSleepStopEvent> *apSink);
void UnregisterForSpellCast(BSTEventSink<TESSpellCastEvent> *apSink);
void UnregisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent> *apSink);
void UnregisterForTerminalMenuItemRun(BSTEventSink<TerminalMenuItemRunEvent> *apSink);
void UnregisterForTopicInfo(BSTEventSink<TESTopicInfoEvent> *apSink);
void UnregisterForTrackedStatsEvent(BSTEventSink<TESTrackedStatsEvent> *apSink);
void UnregisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent> *apSink);
void SendScene(unsigned int auiSceneFormID, TESSceneEvent::SceneEventType aeType, unsigned short ausQuestStageID,
               const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback);
void SendSceneAction(unsigned int auiSceneFormID, unsigned int auiActionID, unsigned int auiQuestFormID, unsigned int auiAliasID,
                     unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback);
void SendScenePhase(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, TESScenePhaseEvent::ScenePhaseEventType aeType,
                    unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback> &apCallback);
void SendTranslationEvent(const NiPointer<TESObjectREFR> &aspRef, TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE aeType);
void UnregisterForTrapHit(BSTEventSink<TESTrapHitEvent> *apSink);
void UnregisterForTrigger(BSTEventSink<TESTriggerEvent> *apSink);
void UnregisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent> *apSink);
void UnregisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent> *apSink);
void UnregisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *apSink);
void UnregisterForWaitStartEvent(BSTEventSink<TESWaitStartEvent> *apSink);
void UnregisterForWaitStopEvent(BSTEventSink<TESWaitStopEvent> *apSink);
void UnregisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent> *apSink);

}  // namespace TESObjectREFR_Events
