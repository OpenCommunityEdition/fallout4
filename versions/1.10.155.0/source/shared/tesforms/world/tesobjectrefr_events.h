#pragma once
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
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace REFREventCallbacks { class IEventCallback; class IEventCallbackFactory; template <class T> class ConcreteEventCallbackFactory; }

namespace REFREventCallbacks {

class IEventCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IEventCallback();
    virtual void operator()() = 0;
    virtual bool Save(BSStorage & arkStorage) const;
protected:
    virtual const BSFixedString & GetType() const = 0;
    virtual bool Load(const BSStorage &);
public:
    static bool LoadAndCreate(const BSStorage & akStorage, BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & arpNewCallback);
};

class IEventCallbackFactory {
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual const char * GetCallbackType() const = 0;
    virtual REFREventCallbacks::IEventCallbackFactory * GetNext() const = 0;
    virtual void SetNext(REFREventCallbacks::IEventCallbackFactory *) = 0;
    IEventCallbackFactory();
    static REFREventCallbacks::IEventCallbackFactory * GetFactory(const char * apType);
protected:
    static void RegisterFactory(REFREventCallbacks::IEventCallbackFactory * apFactory);
    static void UnregisterFactory(const REFREventCallbacks::IEventCallbackFactory * apFactory);
};

template <class T>
class ConcreteEventCallbackFactory : public REFREventCallbacks::IEventCallbackFactory {
    ConcreteEventCallbackFactory(const REFREventCallbacks::ConcreteEventCallbackFactory<T> & apType);
public:
    ConcreteEventCallbackFactory(const char * apType);
    virtual ~ConcreteEventCallbackFactory();
    virtual void Create(BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & apNewObj) const;
    virtual const char * GetCallbackType() const;
    virtual REFREventCallbacks::IEventCallbackFactory * GetNext() const;
    virtual void SetNext(REFREventCallbacks::IEventCallbackFactory * apFactory);
private:
    REFREventCallbacks::ConcreteEventCallbackFactory<T> & operator=(const REFREventCallbacks::ConcreteEventCallbackFactory<T> &);
    char pType[80];
    REFREventCallbacks::IEventCallbackFactory * pNext;
};

}  // namespace REFREventCallbacks

struct BGSEventProcessedEvent {
private:
    BGSEventProcessedEvent(const BGSEventProcessedEvent &);
public:
    BGSEventProcessedEvent(unsigned int auiEventID, bool abStartedQuest);
private:
    BGSEventProcessedEvent & operator=(const BGSEventProcessedEvent &);
public:
    unsigned int uiEventID;  // 0x0
    bool bStartedQuest;  // 0x4
};

struct HolotapeChatterEvent {
private:
    HolotapeChatterEvent(const HolotapeChatterEvent &);
public:
    HolotapeChatterEvent(const NiPointer<TESObjectREFR> & aspRef, const NiPointer<TESObjectREFR> & aspTapeRef, const char * apChatter, float afNumericData, unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID);
private:
    HolotapeChatterEvent & operator=(const HolotapeChatterEvent &);
public:
    NiPointer<TESObjectREFR> spRef;  // 0x0
    BSFixedString strChatter;  // 0x8
    float fNumericData;  // 0x10
    NiPointer<TESObjectREFR> spTapeRef;  // 0x18
    unsigned int uiTapeBaseID;  // 0x20
    unsigned short usTapeUniqueID;  // 0x24
};

struct HolotapePlayEvent {
private:
    HolotapePlayEvent(const HolotapePlayEvent &);
public:
    HolotapePlayEvent(TESObjectREFR * apHolotapeOriginalRef, TESObjectREFR * apTerminal, unsigned int auiHolotapeBaseID, unsigned short ausHolotapeRefID);
private:
    HolotapePlayEvent & operator=(const HolotapePlayEvent &);
public:
    NiPointer<TESObjectREFR> spHolotapeOriginalRef;  // 0x0
    NiPointer<TESObjectREFR> spTerminal;  // 0x8
    unsigned int uiHolotapeBaseID;  // 0x10
    unsigned short usHolotapeRefID;  // 0x14
};

struct TerminalMenuItemRunEvent {
private:
    TerminalMenuItemRunEvent(const TerminalMenuItemRunEvent &);
public:
    TerminalMenuItemRunEvent(unsigned int auiTerminalFormID, unsigned short ausMenuItemID, TESObjectREFR & arTargetRef, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & arspCallback);
private:
    TerminalMenuItemRunEvent & operator=(const TerminalMenuItemRunEvent &);
public:
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spCallback;  // 0x0
    TESObjectREFR & rTargetRef;  // 0x8
    unsigned int uiTerminalFormID;  // 0x10
    unsigned short usMenuItemID;  // 0x14
};

struct TESActivateEvent {
private:
    TESActivateEvent(const TESActivateEvent &);
public:
    TESActivateEvent(const NiPointer<TESObjectREFR> & ahObjectActivated, const NiPointer<TESObjectREFR> & ahActionRef);
private:
    TESActivateEvent & operator=(const TESActivateEvent &);
public:
    NiPointer<TESObjectREFR> hObjectActivated;  // 0x0
    NiPointer<TESObjectREFR> hActionRef;  // 0x8
};

struct TESExitFurnitureEvent {
private:
    TESExitFurnitureEvent(const TESExitFurnitureEvent &);
public:
    TESExitFurnitureEvent(const NiPointer<TESObjectREFR> & aspFurnitureExited, const NiPointer<TESObjectREFR> & aspActionRef);
private:
    TESExitFurnitureEvent & operator=(const TESExitFurnitureEvent &);
public:
    NiPointer<TESObjectREFR> spFurnitureExited;  // 0x0
    NiPointer<TESObjectREFR> spActionRef;  // 0x8
};

struct TESActiveEffectApplyRemoveEvent {
private:
    TESActiveEffectApplyRemoveEvent(const TESActiveEffectApplyRemoveEvent &);
public:
    TESActiveEffectApplyRemoveEvent(const NiPointer<TESObjectREFR> & ahCaster, const NiPointer<TESObjectREFR> & ahTarget, unsigned short ausActiveEffectUniqueID, bool abIsApplied);
private:
    TESActiveEffectApplyRemoveEvent & operator=(const TESActiveEffectApplyRemoveEvent &);
public:
    static const unsigned short usInvalidUniqueID_C;
    NiPointer<TESObjectREFR> hCaster;  // 0x0
    NiPointer<TESObjectREFR> hTarget;  // 0x8
    unsigned short usActiveEffectUniqueID;  // 0x10
    bool bIsApplied;  // 0x12
};

struct TESActorLocationChangeEvent {
private:
    TESActorLocationChangeEvent(const TESActorLocationChangeEvent &);
public:
    TESActorLocationChangeEvent(const NiPointer<TESObjectREFR> & ahRef, BGSLocation * apOldLoc, BGSLocation * apNewLoc);
private:
    TESActorLocationChangeEvent & operator=(const TESActorLocationChangeEvent &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
    BGSLocation * pOldLoc;  // 0x8
    BGSLocation * pNewLoc;  // 0x10
};

struct TESBeginDelayedDLCLoadEvent {
private:
    TESBeginDelayedDLCLoadEvent(const TESBeginDelayedDLCLoadEvent &);
public:
    TESBeginDelayedDLCLoadEvent();
private:
    TESBeginDelayedDLCLoadEvent & operator=(const TESBeginDelayedDLCLoadEvent &);
};

struct TESBookReadEvent {
private:
    TESBookReadEvent(const TESBookReadEvent &);
public:
    TESBookReadEvent(const NiPointer<TESObjectREFR> & ahRef, unsigned short ausUniqueID, unsigned int auiBaseID);
private:
    TESBookReadEvent & operator=(const TESBookReadEvent &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
    unsigned int uiBaseID;  // 0x8
    unsigned short usUniqueID;  // 0xc
};

struct TESCellAttachDetachEvent {
private:
    TESCellAttachDetachEvent(const TESCellAttachDetachEvent &);
public:
    TESCellAttachDetachEvent(const NiPointer<TESObjectREFR> & ahObj, bool abAttached);
private:
    TESCellAttachDetachEvent & operator=(const TESCellAttachDetachEvent &);
public:
    NiPointer<TESObjectREFR> hObj;  // 0x0
    bool bAttached;  // 0x8
};

struct TESCellFullyLoadedEvent {
private:
    TESCellFullyLoadedEvent(const TESCellFullyLoadedEvent & apCell);
public:
    TESCellFullyLoadedEvent(TESObjectCELL * apCell);
private:
    TESCellFullyLoadedEvent & operator=(const TESCellFullyLoadedEvent &);
public:
    TESObjectCELL * pCell;  // 0x0
};

struct TESCellReadyToApplyDecalsEvent {
private:
    TESCellReadyToApplyDecalsEvent(const TESCellReadyToApplyDecalsEvent & apCell);
public:
    TESCellReadyToApplyDecalsEvent(TESObjectCELL * apCell);
private:
    TESCellReadyToApplyDecalsEvent & operator=(const TESCellReadyToApplyDecalsEvent &);
public:
    TESObjectCELL * pCell;  // 0x0
};

struct TESCombatEvent {
    typedef ACTOR_COMBAT_STATE CombatState;
private:
    TESCombatEvent(const TESCombatEvent &);
public:
    TESCombatEvent(const NiPointer<TESObjectREFR> & ahActor, const NiPointer<TESObjectREFR> & ahTarget, ACTOR_COMBAT_STATE aeNewState);
private:
    TESCombatEvent & operator=(const TESCombatEvent &);
public:
    NiPointer<TESObjectREFR> hActor;  // 0x0
    NiPointer<TESObjectREFR> hTargetActor;  // 0x8
    ACTOR_COMBAT_STATE eNewState;  // 0x10
};

struct TESContainerChangedEvent {
private:
    TESContainerChangedEvent(const TESContainerChangedEvent &);
public:
    TESContainerChangedEvent(unsigned int auiOldContainerFormID, unsigned int auiNewContainerFormID, unsigned int auiBaseObjFormID, int aiItemCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID);
private:
    TESContainerChangedEvent & operator=(const TESContainerChangedEvent &);
public:
    unsigned int uiOldContainerFormID;  // 0x0
    unsigned int uiNewContainerFormID;  // 0x4
    unsigned int uiBaseObjFormID;  // 0x8
    int iItemCount;  // 0xc
    unsigned int uiReferenceFormID;  // 0x10
    unsigned short usUniqueID;  // 0x14
};

struct TESDeferredKillEvent {
private:
    TESDeferredKillEvent(const TESDeferredKillEvent &);
public:
    TESDeferredKillEvent(const NiPointer<TESObjectREFR> & ahActorDying, const NiPointer<TESObjectREFR> & ahActorKiller);
private:
    TESDeferredKillEvent & operator=(const TESDeferredKillEvent &);
public:
    NiPointer<TESObjectREFR> hActorDying;  // 0x0
    NiPointer<TESObjectREFR> hActorKiller;  // 0x8
};

struct TESDeathEvent {
private:
    TESDeathEvent(const TESDeathEvent &);
public:
    TESDeathEvent(const NiPointer<TESObjectREFR> & ahActorDying, const NiPointer<TESObjectREFR> & ahActorKiller, bool abDead);
private:
    TESDeathEvent & operator=(const TESDeathEvent &);
public:
    NiPointer<TESObjectREFR> hActorDying;  // 0x0
    NiPointer<TESObjectREFR> hActorKiller;  // 0x8
    bool bDead;  // 0x10
};

struct TESDestructionStageChangedEvent {
private:
    TESDestructionStageChangedEvent(const TESDestructionStageChangedEvent &);
public:
    TESDestructionStageChangedEvent(const NiPointer<TESObjectREFR> & ahObject, unsigned int auiStartingStage, unsigned int auiEndingStage);
private:
    TESDestructionStageChangedEvent & operator=(const TESDestructionStageChangedEvent &);
public:
    NiPointer<TESObjectREFR> hObject;  // 0x0
    unsigned int uiStartingStage;  // 0x8
    unsigned int uiEndingStage;  // 0xc
};

struct TESEnterBleedoutEvent {
private:
    TESEnterBleedoutEvent(const TESEnterBleedoutEvent & ahSubject);
public:
    TESEnterBleedoutEvent(const NiPointer<TESObjectREFR> & ahSubject);
private:
    TESEnterBleedoutEvent & operator=(const TESEnterBleedoutEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
};

struct TESEnterSneakingEvent {
private:
    TESEnterSneakingEvent(const TESEnterSneakingEvent & ahSubject);
public:
    TESEnterSneakingEvent(const NiPointer<TESObjectREFR> & ahSubject);
private:
    TESEnterSneakingEvent & operator=(const TESEnterSneakingEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
};

struct TESEquipEvent {
private:
    TESEquipEvent(const TESEquipEvent &);
public:
    TESEquipEvent(const NiPointer<TESObjectREFR> & ahActor, unsigned int auiBaseObjectFormID, unsigned short ausUniqueID, unsigned int auiOriginalRefrFormID, bool abEquipped);
private:
    TESEquipEvent & operator=(const TESEquipEvent &);
public:
    NiPointer<TESObjectREFR> hActor;  // 0x0
    unsigned int uiBaseObjectFormID;  // 0x8
    unsigned int uiOriginalRefrFormID;  // 0xc
    unsigned short usUniqueID;  // 0x10
    bool bEquipped;  // 0x12
};

struct TESFormDeleteEvent {
private:
    TESFormDeleteEvent(const TESFormDeleteEvent & auiFormID);
public:
    TESFormDeleteEvent(unsigned int auiFormID);
private:
    TESFormDeleteEvent & operator=(const TESFormDeleteEvent &);
public:
    unsigned int uiFormID;  // 0x0
};

struct TESFormIDRemapEvent {
private:
    TESFormIDRemapEvent(const TESFormIDRemapEvent &);
public:
    TESFormIDRemapEvent(unsigned int auiOldID, unsigned int auiNewID);
private:
    TESFormIDRemapEvent & operator=(const TESFormIDRemapEvent &);
public:
    unsigned int uiOldID;  // 0x0
    unsigned int uiNewID;  // 0x4
};

struct TESCommandModeCompleteCommandEvent {
private:
    TESCommandModeCompleteCommandEvent(const TESCommandModeCompleteCommandEvent &);
public:
    TESCommandModeCompleteCommandEvent(const NiPointer<TESObjectREFR> & ahSubject, const NiPointer<TESObjectREFR> & ahTarget, int aiCommandValue);
private:
    TESCommandModeCompleteCommandEvent & operator=(const TESCommandModeCompleteCommandEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
    NiPointer<TESObjectREFR> hTarget;  // 0x8
    int iCommand;  // 0x10
};

struct TESCommandModeEnterEvent {
private:
    TESCommandModeEnterEvent(const TESCommandModeEnterEvent & ahSubject);
public:
    TESCommandModeEnterEvent(const NiPointer<TESObjectREFR> & ahSubject);
private:
    TESCommandModeEnterEvent & operator=(const TESCommandModeEnterEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
};

struct TESCommandModeExitEvent {
private:
    TESCommandModeExitEvent(const TESCommandModeExitEvent & ahSubject);
public:
    TESCommandModeExitEvent(const NiPointer<TESObjectREFR> & ahSubject);
private:
    TESCommandModeExitEvent & operator=(const TESCommandModeExitEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
};

struct TESCommandModeGiveCommandEvent {
private:
    TESCommandModeGiveCommandEvent(const TESCommandModeGiveCommandEvent &);
public:
    TESCommandModeGiveCommandEvent(const NiPointer<TESObjectREFR> & ahSubject, const NiPointer<TESObjectREFR> & ahTarget, int aiCommandValue);
private:
    TESCommandModeGiveCommandEvent & operator=(const TESCommandModeGiveCommandEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
    NiPointer<TESObjectREFR> hTarget;  // 0x8
    int iCommand;  // 0x10
};

struct TESEscortWaitStartEvent {
private:
    TESEscortWaitStartEvent(const TESEscortWaitStartEvent & ahSubject);
public:
    TESEscortWaitStartEvent(const NiPointer<TESObjectREFR> & ahSubject);
private:
    TESEscortWaitStartEvent & operator=(const TESEscortWaitStartEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
};

struct TESEscortWaitStopEvent {
private:
    TESEscortWaitStopEvent(const TESEscortWaitStopEvent & ahSubject);
public:
    TESEscortWaitStopEvent(const NiPointer<TESObjectREFR> & ahSubject);
private:
    TESEscortWaitStopEvent & operator=(const TESEscortWaitStopEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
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
    TESFurnitureEvent(const NiPointer<TESObjectREFR> & ahActor, const NiPointer<TESObjectREFR> & ahTarget, TESFurnitureEvent::FurnitureEventType aeEventType);
private:
    TESFurnitureEvent & operator=(const TESFurnitureEvent &);
public:
    NiPointer<TESObjectREFR> hActor;  // 0x0
    NiPointer<TESObjectREFR> hTargetFurniture;  // 0x8
    TESFurnitureEvent::FurnitureEventType eType;  // 0x10
};

struct TESGrabReleaseEvent {
private:
    TESGrabReleaseEvent(const TESGrabReleaseEvent &);
public:
    TESGrabReleaseEvent(const NiPointer<TESObjectREFR> & apRef, bool abGrabbed);
private:
    TESGrabReleaseEvent & operator=(const TESGrabReleaseEvent &);
public:
    NiPointer<TESObjectREFR> pRef;  // 0x0
    bool bGrabbed;  // 0x8
};

class TESHitEvent {
    TESHitEvent(const TESHitEvent & arHitData);
public:
    TESHitEvent(const HitData & arHitData);
    TESHitEvent(const NiPointer<TESObjectREFR> & aspTarget, const NiPointer<TESObjectREFR> & aspCause, unsigned int auiSourceFormID, unsigned int auiProjectileFormID, const BSFixedString & arMaterial);
    TESObjectREFR * GetTarget() const;
    TESObjectREFR * GetCause() const;
    const BSFixedString & GetMaterial() const;
    unsigned int GetSourceFormID() const;
    unsigned int GetProjectileFormID() const;
    const HitData & QHitData() const;
    bool QUsesHitData() const;
    bool GetPowerAttack() const;
    bool GetSneakAttack() const;
    bool GetBashAttack() const;
    bool GetHitBlocked() const;
private:
    TESHitEvent & operator=(const TESHitEvent &);
    HitData HitData;  // 0x0
    NiPointer<TESObjectREFR> spTarget;  // 0xe0
    NiPointer<TESObjectREFR> spCause;  // 0xe8
    BSFixedString Material;  // 0xf0
    unsigned int uiSourceFormID;  // 0xf8
    unsigned int uiProjectileFormID;  // 0xfc
    bool bUsesHitData;  // 0x100
};

struct TESInitScriptEvent {
private:
    TESInitScriptEvent(const TESInitScriptEvent & ahObjectInitialized);
public:
    TESInitScriptEvent(const NiPointer<TESObjectREFR> & ahObjectInitialized);
private:
    TESInitScriptEvent & operator=(const TESInitScriptEvent &);
public:
    NiPointer<TESObjectREFR> hObjectInitialized;  // 0x0
};

struct TESConsciousnessEvent {
private:
    TESConsciousnessEvent(const TESConsciousnessEvent &);
public:
    TESConsciousnessEvent(bool abUnconscious, const NiPointer<TESObjectREFR> & aspTarget);
private:
    TESConsciousnessEvent & operator=(const TESConsciousnessEvent &);
public:
    NiPointer<TESObjectREFR> spTarget;  // 0x0
    bool bUnconscious;  // 0x8
};

struct TESLimbCrippleEvent {
private:
    TESLimbCrippleEvent(const TESLimbCrippleEvent &);
public:
    TESLimbCrippleEvent(const ActorValueInfo & arActorValue, bool abCrippled, const NiPointer<TESObjectREFR> & aspTarget, bool abPartial);
private:
    TESLimbCrippleEvent & operator=(const TESLimbCrippleEvent &);
public:
    NiPointer<TESObjectREFR> spTarget;  // 0x0
    const ActorValueInfo * pActorValue;  // 0x8
    bool bCrippled;  // 0x10
    bool bPartial;  // 0x11
};

struct TESLocationClearedEvent {
private:
    TESLocationClearedEvent(const TESLocationClearedEvent & apLoc);
public:
    TESLocationClearedEvent(const BGSLocation * apLoc);
private:
    TESLocationClearedEvent & operator=(const TESLocationClearedEvent &);
public:
    const BGSLocation * pLoc;  // 0x0
};

struct TESLockChangedEvent {
private:
    TESLockChangedEvent(const TESLockChangedEvent & ahLockedObject);
public:
    TESLockChangedEvent(const NiPointer<TESObjectREFR> & ahLockedObject);
private:
    TESLockChangedEvent & operator=(const TESLockChangedEvent &);
public:
    NiPointer<TESObjectREFR> hLockedObject;  // 0x0
};

struct TESLoadGameEvent {
private:
    TESLoadGameEvent(const TESLoadGameEvent &);
public:
    TESLoadGameEvent();
private:
    TESLoadGameEvent & operator=(const TESLoadGameEvent &);
};

struct TESMagicEffectApplyEvent {
private:
    TESMagicEffectApplyEvent(const TESMagicEffectApplyEvent &);
public:
    TESMagicEffectApplyEvent(const NiPointer<TESObjectREFR> & ahTarget, const NiPointer<TESObjectREFR> & ahCaster, unsigned int auiMagicEffectFormID);
private:
    TESMagicEffectApplyEvent & operator=(const TESMagicEffectApplyEvent &);
public:
    NiPointer<TESObjectREFR> hTarget;  // 0x0
    NiPointer<TESObjectREFR> hCaster;  // 0x8
    unsigned int uiMagicEffectFormID;  // 0x10
};

struct TESMagicWardHitEvent {
private:
    TESMagicWardHitEvent(const TESMagicWardHitEvent &);
public:
    TESMagicWardHitEvent(const NiPointer<TESObjectREFR> & aspTarget, const NiPointer<TESObjectREFR> & aspCaster, unsigned int auiSpellFormID, unsigned int auiStatus);
private:
    TESMagicWardHitEvent & operator=(const TESMagicWardHitEvent &);
public:
    NiPointer<TESObjectREFR> spTarget;  // 0x0
    NiPointer<TESObjectREFR> spCaster;  // 0x8
    unsigned int uiSpellFormID;  // 0x10
    unsigned int uiStatus;  // 0x14
};

struct TESObjectLoadedEvent {
private:
    TESObjectLoadedEvent(const TESObjectLoadedEvent &);
public:
    TESObjectLoadedEvent(unsigned int auiFormID, bool abLoaded);
private:
    TESObjectLoadedEvent & operator=(const TESObjectLoadedEvent &);
public:
    unsigned int uiFormID;  // 0x0
    bool bLoaded;  // 0x4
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
    TESObjectREFRTranslationEvent(const NiPointer<TESObjectREFR> & aspRef, TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE aeType);
private:
    const TESObjectREFRTranslationEvent & operator=(const TESObjectREFRTranslationEvent &);
public:
    NiPointer<TESObjectREFR> spRef;  // 0x0
    TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE eType;  // 0x8
};

struct TESOpenCloseEvent {
private:
    TESOpenCloseEvent(const TESOpenCloseEvent &);
public:
    TESOpenCloseEvent(const NiPointer<TESObjectREFR> & apRef, const NiPointer<TESObjectREFR> & apActiveRef, bool abOpened);
private:
    TESOpenCloseEvent & operator=(const TESOpenCloseEvent &);
public:
    NiPointer<TESObjectREFR> pRef;  // 0x0
    NiPointer<TESObjectREFR> pActiveRef;  // 0x8
    bool bOpened;  // 0x10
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
    TESPackageEvent(unsigned int auiPackageFormID, const NiPointer<TESObjectREFR> & ahActorRef, TESPackageEvent::PackageEventType aeEventType);
private:
    TESPackageEvent & operator=(const TESPackageEvent &);
public:
    NiPointer<TESObjectREFR> hActorRef;  // 0x0
    unsigned int uiPackageFormID;  // 0x8
    TESPackageEvent::PackageEventType eType;  // 0xc
};

struct TESPerkEntryRunEvent {
private:
    TESPerkEntryRunEvent(const TESPerkEntryRunEvent &);
public:
    TESPerkEntryRunEvent(unsigned int auiPerkFormID, unsigned short ausPerkEntryID, const NiPointer<TESObjectREFR> & apTargetRef, const NiPointer<TESObjectREFR> & apPerkOwner);
private:
    TESPerkEntryRunEvent & operator=(const TESPerkEntryRunEvent &);
public:
    NiPointer<TESObjectREFR> pTargetRef;  // 0x0
    NiPointer<TESObjectREFR> pPerkOwner;  // 0x8
    unsigned int uiPerkFormID;  // 0x10
    unsigned short usPerkEntryID;  // 0x14
};

struct TESPickpocketFailedEvent {
private:
    TESPickpocketFailedEvent(const TESPickpocketFailedEvent & aspVictimRef);
public:
    TESPickpocketFailedEvent(const NiPointer<TESObjectREFR> & aspVictimRef);
private:
    TESPickpocketFailedEvent & operator=(const TESPickpocketFailedEvent &);
public:
    NiPointer<TESObjectREFR> spVictimRef;  // 0x0
};

struct TESQuestInitEvent {
private:
    TESQuestInitEvent(const TESQuestInitEvent & auiQuestFormID);
public:
    TESQuestInitEvent(unsigned int auiQuestFormID);
private:
    TESQuestInitEvent & operator=(const TESQuestInitEvent &);
public:
    unsigned int uiQuestFormID;  // 0x0
};

struct TESQuestStageEvent {
private:
    TESQuestStageEvent(const TESQuestStageEvent &);
public:
    TESQuestStageEvent(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & apCallback);
private:
    TESQuestStageEvent & operator=(const TESQuestStageEvent &);
public:
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x0
    unsigned int uiQuestFormID;  // 0x8
    unsigned short usStageID;  // 0xc
    unsigned char ucItemID;  // 0xe
};

struct TESQuestStageItemDoneEvent {
private:
    TESQuestStageItemDoneEvent(const TESQuestStageItemDoneEvent &);
public:
    TESQuestStageItemDoneEvent(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID);
private:
    TESQuestStageItemDoneEvent & operator=(const TESQuestStageItemDoneEvent &);
public:
    unsigned int uiQuestFormID;  // 0x0
    unsigned short usStageID;  // 0x4
    unsigned char ucItemID;  // 0x6
};

struct TESQuestStartStopEvent {
private:
    TESQuestStartStopEvent(const TESQuestStartStopEvent &);
public:
    TESQuestStartStopEvent(unsigned int auiQuestFormID, bool abQuestStarted, bool abQuestFailed);
private:
    TESQuestStartStopEvent & operator=(const TESQuestStartStopEvent &);
public:
    unsigned int uiQuestFormID;  // 0x0
    bool bQuestStarted;  // 0x4
    bool bQuestFailed;  // 0x5
};

struct TESResolveNPCTemplatesEvent {
private:
    TESResolveNPCTemplatesEvent(const TESResolveNPCTemplatesEvent & auiNPCFormID);
public:
    TESResolveNPCTemplatesEvent(unsigned int auiNPCFormID);
private:
    TESResolveNPCTemplatesEvent & operator=(const TESResolveNPCTemplatesEvent &);
public:
    unsigned int uiNPCFormID;  // 0x0
};

struct TESResetEvent {
private:
    TESResetEvent(const TESResetEvent & ahObject);
public:
    TESResetEvent(const NiPointer<TESObjectREFR> & ahObject);
private:
    TESResetEvent & operator=(const TESResetEvent &);
public:
    NiPointer<TESObjectREFR> hObject;  // 0x0
};

struct TESSceneEvent {
    enum SceneEventType {
        SCENE_BEGIN,
        SCENE_END,
    };
private:
    TESSceneEvent(const TESSceneEvent &);
public:
    TESSceneEvent(unsigned int auiSceneFormID, TESSceneEvent::SceneEventType aeEventType, unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & apCallback);
private:
    TESSceneEvent & operator=(const TESSceneEvent &);
public:
    unsigned int uiSceneFormID;  // 0x0
    TESSceneEvent::SceneEventType eType;  // 0x4
    unsigned short usQuestStageID;  // 0x8
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x10
};

struct TESSceneActionEvent {
private:
    TESSceneActionEvent(const TESSceneActionEvent &);
public:
    TESSceneActionEvent(unsigned int auiSceneFormID, unsigned int auiActionID, unsigned int auiQuestFormID, unsigned int auiRefAliasID, unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & apCallback);
private:
    TESSceneActionEvent & operator=(const TESSceneActionEvent &);
public:
    unsigned int uiSceneFormID;  // 0x0
    unsigned int uiActionID;  // 0x4
    unsigned int uiQuestFormID;  // 0x8
    unsigned int uiRefAliasID;  // 0xc
    unsigned short usQuestStageID;  // 0x10
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x18
};

struct TESScenePhaseEvent {
    enum ScenePhaseEventType {
        PHASE_BEGIN,
        PHASE_END,
    };
private:
    TESScenePhaseEvent(const TESScenePhaseEvent &);
public:
    TESScenePhaseEvent(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, TESScenePhaseEvent::ScenePhaseEventType aeEventType, unsigned short ausQuestStageID, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & apCallback);
private:
    TESScenePhaseEvent & operator=(const TESScenePhaseEvent &);
public:
    unsigned int uiSceneFormID;  // 0x0
    unsigned int uiPhaseIndex;  // 0x4
    TESScenePhaseEvent::ScenePhaseEventType eType;  // 0x8
    unsigned short usQuestStageID;  // 0xc
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x10
};

struct TESSellEvent {
private:
    TESSellEvent(const TESSellEvent &);
public:
    TESSellEvent(const NiPointer<TESObjectREFR> & ahSellerActor, unsigned int auiBuyerID, unsigned short ausUniqueID);
private:
    TESSellEvent & operator=(const TESSellEvent &);
public:
    NiPointer<TESObjectREFR> hSellerActor;  // 0x0
    unsigned int uiBuyerID;  // 0x8
    unsigned short usUniqueID;  // 0xc
};

struct TESSleepStopEvent {
private:
    TESSleepStopEvent(const TESSleepStopEvent &);
public:
    TESSleepStopEvent(bool abInterrupted, const NiPointer<TESObjectREFR> ahBed);
private:
    TESSleepStopEvent & operator=(const TESSleepStopEvent &);
public:
    bool bInterrupted;  // 0x0
    NiPointer<TESObjectREFR> hBed;  // 0x8
};

struct TESSleepStartEvent {
private:
    TESSleepStartEvent(const TESSleepStartEvent &);
public:
    TESSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR> ahBed);
private:
    TESSleepStartEvent & operator=(const TESSleepStartEvent &);
public:
    float fStartTime;  // 0x0
    float fDesiredEndTime;  // 0x4
    NiPointer<TESObjectREFR> hBed;  // 0x8
};

struct TESSpellCastEvent {
private:
    TESSpellCastEvent(const TESSpellCastEvent &);
public:
    TESSpellCastEvent(const NiPointer<TESObjectREFR> & ahCaster, unsigned int auiSpellFormID);
private:
    TESSpellCastEvent & operator=(const TESSpellCastEvent &);
public:
    NiPointer<TESObjectREFR> hCaster;  // 0x0
    unsigned int uiSpellFormID;  // 0x8
};

struct TESTopicInfoEvent {
    enum TopicInfoEventType {
        TOPIC_BEGIN,
        TOPIC_END,
    };
private:
    TESTopicInfoEvent(const TESTopicInfoEvent &);
public:
    TESTopicInfoEvent(unsigned int auiTopicInfoFormID, const NiPointer<TESObjectREFR> & ahSpeakerRef, TESTopicInfoEvent::TopicInfoEventType aeEventType, unsigned short ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & apCallback);
private:
    TESTopicInfoEvent & operator=(const TESTopicInfoEvent &);
public:
    NiPointer<TESObjectREFR> hSpeakerRef;  // 0x0
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x8
    unsigned int uiTopicInfoFormID;  // 0x10
    TESTopicInfoEvent::TopicInfoEventType eType;  // 0x14
    unsigned short usStage;  // 0x18
};

struct TESTrackedStatsEvent {
private:
    TESTrackedStatsEvent(const TESTrackedStatsEvent &);
public:
    TESTrackedStatsEvent(const BSFixedString & arStat, int aiValue);
private:
    TESTrackedStatsEvent & operator=(const TESTrackedStatsEvent &);
public:
    BSFixedString sStat;  // 0x0
    int iValue;  // 0x8
};

struct TESTriggerEvent {
private:
    TESTriggerEvent(const TESTriggerEvent &);
public:
    TESTriggerEvent(const NiPointer<TESObjectREFR> & ahTrigger, const NiPointer<TESObjectREFR> & ahActionRef);
private:
    TESTriggerEvent & operator=(const TESTriggerEvent &);
public:
    NiPointer<TESObjectREFR> hTrigger;  // 0x0
    NiPointer<TESObjectREFR> hActionRef;  // 0x8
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
    TESTrapHitEvent(TESTrapHitEvent::TrapHitEventType aeEventType, const NiPointer<TESObjectREFR> & ahTrap, const NiPointer<TESObjectREFR> & ahActionRef, const hkVector4f & arTrapVelocity, const hkVector4f & arTrapLocation, unsigned int aeMaterial, bool abInitialHit, hknpMotionPropertiesId::Preset aeMotionType);
private:
    TESTrapHitEvent & operator=(const TESTrapHitEvent &);
public:
    TESTrapHitEvent::TrapHitEventType eEventType;  // 0x10
    hkVector4f trapVelocity;  // 0x20
    hkVector4f trapLocation;  // 0x30
    unsigned int eMaterial;  // 0x40
    hknpMotionPropertiesId::Preset eMotionType;  // 0x44
    bool bInitialHit;  // 0x48
};

struct TESTriggerEnterEvent {
private:
    TESTriggerEnterEvent(const TESTriggerEnterEvent &);
public:
    TESTriggerEnterEvent(const NiPointer<TESObjectREFR> & ahTrigger, const NiPointer<TESObjectREFR> & ahActionRef);
private:
    TESTriggerEnterEvent & operator=(const TESTriggerEnterEvent &);
public:
    NiPointer<TESObjectREFR> hTrigger;  // 0x0
    NiPointer<TESObjectREFR> hActionRef;  // 0x8
};

struct TESTriggerLeaveEvent {
private:
    TESTriggerLeaveEvent(const TESTriggerLeaveEvent &);
public:
    TESTriggerLeaveEvent(const NiPointer<TESObjectREFR> & ahTrigger, const NiPointer<TESObjectREFR> & ahActionRef);
private:
    TESTriggerLeaveEvent & operator=(const TESTriggerLeaveEvent &);
public:
    NiPointer<TESObjectREFR> hTrigger;  // 0x0
    NiPointer<TESObjectREFR> hActionRef;  // 0x8
};

struct TESUniqueIDChangeEvent {
private:
    TESUniqueIDChangeEvent(const TESUniqueIDChangeEvent &);
public:
    TESUniqueIDChangeEvent(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID, unsigned int auiNewBaseID, unsigned int auiObjectID);
private:
    TESUniqueIDChangeEvent & operator=(const TESUniqueIDChangeEvent &);
public:
    static const unsigned short usInvalidUniqueID_C;
    unsigned int uiOldBaseID;  // 0x0
    unsigned int uiNewBaseID;  // 0x4
    unsigned int uiObjectID;  // 0x8
    unsigned short usOldUniqueID;  // 0xc
    unsigned short usNewUniqueID;  // 0xe
};

struct TESWaitStartEvent {
private:
    TESWaitStartEvent(const TESWaitStartEvent &);
public:
    TESWaitStartEvent(float afStartTime, float afDesiredEndTime);
private:
    TESWaitStartEvent & operator=(const TESWaitStartEvent &);
public:
    float fStartTime;  // 0x0
    float fDesiredEndTime;  // 0x4
};

struct TESWaitStopEvent {
private:
    TESWaitStopEvent(const TESWaitStopEvent & abInterrupted);
public:
    TESWaitStopEvent(bool abInterrupted);
private:
    TESWaitStopEvent & operator=(const TESWaitStopEvent &);
public:
    bool bInterrupted;  // 0x0
};

struct TESSwitchRaceCompleteEvent {
private:
    TESSwitchRaceCompleteEvent(const TESSwitchRaceCompleteEvent & ahSubject);
public:
    TESSwitchRaceCompleteEvent(const NiPointer<TESObjectREFR> & ahSubject);
private:
    TESSwitchRaceCompleteEvent & operator=(const TESSwitchRaceCompleteEvent &);
public:
    NiPointer<TESObjectREFR> hSubject;  // 0x0
};

struct TESPickNewIdleEvent {
private:
    TESPickNewIdleEvent(const TESPickNewIdleEvent & aspSubject);
public:
    TESPickNewIdleEvent(const NiPointer<TESObjectREFR> & aspSubject);
private:
    TESPickNewIdleEvent & operator=(const TESPickNewIdleEvent &);
public:
    NiPointer<TESObjectREFR> spSubject;  // 0x0
};

struct TESOnPCDialogueTargetEvent {
private:
    TESOnPCDialogueTargetEvent(const TESOnPCDialogueTargetEvent & ahRef);
public:
    TESOnPCDialogueTargetEvent(const NiPointer<TESObjectREFR> & ahRef);
private:
    TESOnPCDialogueTargetEvent & operator=(const TESOnPCDialogueTargetEvent &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
};

struct BGSLocationLoadedEvent {
private:
    BGSLocationLoadedEvent(const BGSLocationLoadedEvent & arLocation);
public:
    BGSLocationLoadedEvent(BGSLocation & arLocation);
private:
    BGSLocationLoadedEvent & operator=(const BGSLocationLoadedEvent &);
public:
    BGSLocation * pLocation;  // 0x0
};

struct BGSRadiationDamageEvent {
private:
    BGSRadiationDamageEvent(const BGSRadiationDamageEvent &);
public:
    BGSRadiationDamageEvent(const NiPointer<TESObjectREFR> & ahRef, bool abIngested);
private:
    BGSRadiationDamageEvent & operator=(const BGSRadiationDamageEvent &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
    bool bIngested;  // 0x8
};

struct BGSOnPlayerHealTeammateEvent {
private:
    BGSOnPlayerHealTeammateEvent(const BGSOnPlayerHealTeammateEvent & ahRef);
public:
    BGSOnPlayerHealTeammateEvent(const NiPointer<TESObjectREFR> & ahRef);
private:
    BGSOnPlayerHealTeammateEvent & operator=(const BGSOnPlayerHealTeammateEvent &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
};

struct BGSOnPlayerCompanionDismiss {
private:
    BGSOnPlayerCompanionDismiss(const BGSOnPlayerCompanionDismiss & ahRef);
public:
    BGSOnPlayerCompanionDismiss(const NiPointer<TESObjectREFR> & ahRef);
private:
    BGSOnPlayerCompanionDismiss & operator=(const BGSOnPlayerCompanionDismiss &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
};

struct BGSOnPlayerFallLongDistances {
private:
    BGSOnPlayerFallLongDistances(const BGSOnPlayerFallLongDistances & afDamage);
public:
    BGSOnPlayerFallLongDistances(float afDamage);
private:
    BGSOnPlayerFallLongDistances & operator=(const BGSOnPlayerFallLongDistances &);
public:
    float fDamage;  // 0x0
};

struct BGSOnPlayerModArmorWeaponEvent {
private:
    BGSOnPlayerModArmorWeaponEvent(const BGSOnPlayerModArmorWeaponEvent &);
public:
    BGSOnPlayerModArmorWeaponEvent(TESBoundObject * apObject, BGSMod::Attachment::Mod * apModObject);
private:
    BGSOnPlayerModArmorWeaponEvent & operator=(const BGSOnPlayerModArmorWeaponEvent &);
public:
    TESBoundObject * pObject;  // 0x0
    BGSMod::Attachment::Mod * pModObject;  // 0x8
};

struct BGSOnPlayerCreateRobotEvent {
private:
    BGSOnPlayerCreateRobotEvent(const BGSOnPlayerCreateRobotEvent & aspRobot);
public:
    BGSOnPlayerCreateRobotEvent(const NiPointer<TESObjectREFR> & aspRobot);
private:
    BGSOnPlayerCreateRobotEvent & operator=(const BGSOnPlayerCreateRobotEvent &);
public:
    NiPointer<TESObjectREFR> spRobot;  // 0x0
};

struct BGSOnPlayerModRobotEvent {
private:
    BGSOnPlayerModRobotEvent(const BGSOnPlayerModRobotEvent &);
public:
    BGSOnPlayerModRobotEvent(const NiPointer<TESObjectREFR> & aspRobot, BGSMod::Attachment::Mod * apModObject);
private:
    BGSOnPlayerModRobotEvent & operator=(const BGSOnPlayerModRobotEvent &);
public:
    NiPointer<TESObjectREFR> spRobot;  // 0x0
    BGSMod::Attachment::Mod * pModObject;  // 0x8
};

struct BGSOnPlayerFireWeaponEvent {
private:
    BGSOnPlayerFireWeaponEvent(const BGSOnPlayerFireWeaponEvent & apObject);
public:
    BGSOnPlayerFireWeaponEvent(TESBoundObject * apObject);
private:
    BGSOnPlayerFireWeaponEvent & operator=(const BGSOnPlayerFireWeaponEvent &);
public:
    TESBoundObject * pObject;  // 0x0
};

struct BGSOnPlayerSwimmingEvent {
private:
    BGSOnPlayerSwimmingEvent(const BGSOnPlayerSwimmingEvent &);
public:
    BGSOnPlayerSwimmingEvent();
private:
    BGSOnPlayerSwimmingEvent & operator=(const BGSOnPlayerSwimmingEvent &);
};

struct BGSOnPlayerEnterVertibirdEvent {
private:
    BGSOnPlayerEnterVertibirdEvent(const BGSOnPlayerEnterVertibirdEvent & ahRef);
public:
    BGSOnPlayerEnterVertibirdEvent(const NiPointer<TESObjectREFR> & ahRef);
private:
    BGSOnPlayerEnterVertibirdEvent & operator=(const BGSOnPlayerEnterVertibirdEvent &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
};

struct BGSOnPlayerUseWorkBenchEvent {
private:
    BGSOnPlayerUseWorkBenchEvent(const BGSOnPlayerUseWorkBenchEvent & ahRef);
public:
    BGSOnPlayerUseWorkBenchEvent(const NiPointer<TESObjectREFR> & ahRef);
private:
    BGSOnPlayerUseWorkBenchEvent & operator=(const BGSOnPlayerUseWorkBenchEvent &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
};

struct BGSOnSpeechChallengeAvailable {
private:
    BGSOnSpeechChallengeAvailable(const BGSOnSpeechChallengeAvailable & ahRef);
public:
    BGSOnSpeechChallengeAvailable(const NiPointer<TESObjectREFR> & ahRef);
private:
    BGSOnSpeechChallengeAvailable & operator=(const BGSOnSpeechChallengeAvailable &);
public:
    NiPointer<TESObjectREFR> hRef;  // 0x0
};

struct WorkshopNPCTransferEvent {
private:
    WorkshopNPCTransferEvent(const WorkshopNPCTransferEvent &);
public:
    WorkshopNPCTransferEvent(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > & aspWNPCRef, const BGSLocation * apLocation, const BGSKeyword * apActionKW);
private:
    WorkshopNPCTransferEvent & operator=(const WorkshopNPCTransferEvent &);
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spWNPCRef;  // 0x0
    const BGSLocation * pLocation;  // 0x8
    const BGSKeyword * pActionKW;  // 0x10
};
