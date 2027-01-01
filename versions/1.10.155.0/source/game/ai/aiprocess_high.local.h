#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcollisionquery.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementlargedelta.h"
#include "bspathfinding/movementupdatedata.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/nonmorphfacemanagement.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/tesshout.h"

class Actor;
class ActorKnowledge;
class ActorValueInfo;
class BGSAttackData;
class BGSKeyword;
class BGSSoundOutput;
class BSNavmesh;
class BSTArrayHeapAllocator;
class Crime;
class DialogueItem;
class HandleManager;
class IAIWorldLocation;
class LipSynchAnim;
class MagicItem;
class NiBillboardNode;
class NiNode;
class PathingRequest;
class SpellItem;
class TESForm;
class TESIdleForm;
class TESObjectREFR;
class TESPackage;
class TESTopic;
class TESTopicInfo;
struct BGSEventProcessedEvent;
struct DetectionEvent;
struct IDLE_REPLAY_DELAY;
struct MiddleHighProcessData;
struct QueuedDialogueType;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace AnimationSpeedInformationTypes { struct AnimationStateAdjustment; }
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace FirstThirdPersonSwitch { struct Event; }
namespace LipSynchAnimDB { struct DBTraits; }

namespace `anonymous-namespace' {

struct AvoidAreaStruct {
    AvoidAreaStruct();
    BSPathingAvoidNode AvoidNode;  // 0x0
    float fTimeExpire;  // 0x24
    TESObjectREFR * pRefObj;  // 0x28
    `anonymous-namespace'::AvoidAreaStruct * pNext;  // 0x30
};

struct RandomDialogueFunctor {
    RandomDialogueFunctor();
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
    Actor * pStartActor;  // 0x0
};

class StandardDetectionListener : public DetectionListener {
public:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge *);
    virtual void DetectionListenerAdded(ActorKnowledge *);
    virtual void DetectionListenerRemoved(ActorKnowledge *);
};

struct ReanimateData {
    ReanimateData();
    void Invalidate();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;  // 0x0
    MagicItem * pReanimateSpell;  // 0x8
};

struct GunStateData {
    bhkCollisionQueryResultHandle CollisionRequest;  // 0x0
    AITimer UpdateTimer;  // 0x8
    AITimeStamp fGunStateChangedTimeStamp;  // 0x10
};

}  // namespace `anonymous-namespace'

struct QueuedDialogueType {
    QueuedDialogueType();
    DIALOGUE_TYPE eType;  // 0x0
    DIALOGUE_SUBTYPE eSubtype;  // 0x4
    TESTopic * pTopic;  // 0x8
    TESTopicInfo * pInfo;  // 0x10
    TESObjectREFR * pTarget;  // 0x18
};

struct HighProcessData {
    HighProcessData();
    ~HighProcessData();
    static const unsigned int CRCHISTORYSTORAGESIZE;
    NonMorphFaceManagement::InstanceData NonMorphChannelsInstance;  // 0x0
    `anonymous-namespace'::GunStateData GunState;  // 0x8
    BSTSmallArray<IDLE_REPLAY_DELAY, 1> replayDelayA;  // 0x20
    VOICE_STATE eVoiceState;  // 0x40
    TESShout * pCurrentShout;  // 0x48
    TESShout::VariationID eCurrentShoutVariation;  // 0x50
    float fVoiceTimeElapsed;  // 0x54
    float fVoiceRecoveryTime;  // 0x58
    float fHealthRegenDelay;  // 0x5c
    float fConditionRegenDelay;  // 0x60
    float fStaminaRegenDelay;  // 0x64
    float fAPRegenDelay;  // 0x68
    float fRadsRegenDelay;  // 0x6c
    const IAIWorldLocation * pSandBoxLocation;  // 0x70
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> LastSpokenToArray;  // 0x78
    BGSAnimationSequencer AnimSequencer;  // 0x90
    NiPoint3 PathingCurrentMovementSpeed;  // 0xc8
    NiPoint3 PathingCurrentRotationSpeed;  // 0xd4
    NiPoint3 PathingDesiredPosition;  // 0xe0
    NiPoint3 PathingDesiredOrientation;  // 0xec
    NiPoint3 PathingDesiredMovementSpeed;  // 0xf8
    NiPoint3 PathingDesiredRotationSpeed;  // 0x104
    MovementLargeDelta::IdleSelectionData PathingIdleSelectionEnums;  // 0x110
    ActorMovementData MovementOutput;  // 0x120
    float fMotionFeedbackTimer;  // 0x170
    float fLastBumpDirection;  // 0x174
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastExtDoorActivated;  // 0x178
    float fActivationHeight;  // 0x17c
    `anonymous-namespace'::ReanimateData MyReanimateData;  // 0x180
    unsigned int uiCRCA[3];  // 0x190
    Movement::TypeData CurrentMovementType;  // 0x1a0
    AIProcess::FADE_STATE eFadeState;  // 0x220
    float fFadeAlpha;  // 0x224
    TESObjectREFR * pTeleportFadeRef;  // 0x228
    float fElevatorFadeTimer;  // 0x230
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > HeadTrackingTargets[6];  // 0x234
    bool HeadTrackingTargetFlags[6];  // 0x24c
    float fHeadTrackTargetTimer;  // 0x254
    NiPoint3 HeadTrackTargetOffset;  // 0x258
    float fHeadTrackHoldOffsetHoldTimer;  // 0x264
    float fHeadTrackTargetOffsetTimer;  // 0x268
    unsigned int uiEyeTrackHandle;  // 0x26c
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastTarget;  // 0x270
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPathLookAtTarget;  // 0x274
    BSPathingLocation CachedPathingLocation;  // 0x278
    BSNavmesh * pCachedPathingLocationNavmesh;  // 0x2a8
    BSSpinLock CachedPathingLocationLock;  // 0x2b0
    float fPrevTailPitchChange;  // 0x2b8
    float fCachedActorHeight;  // 0x2bc
    AITimeStamp fBumpTimer;  // 0x2c0
    AITimeStamp fBumpReactionTimer;  // 0x2c4
    BUMP_TYPE eBumped;  // 0x2c8
    float fTakeBackTimer;  // 0x2cc
    `anonymous-namespace'::AvoidAreaStruct * pAvoidAreas;  // 0x2d0
    float fAvoidWaitTimer;  // 0x2d8
    PLAYER_ACTION ePlayerActionReactionType;  // 0x2dc
    BSFixedStringCS strVoiceSubtitle;  // 0x2e0
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator> KnowledgeArray;  // 0x2e8
    BSReadWriteLock KnowledgeLock;  // 0x300
    BSTArray<QueuedDialogueType *, BSTArrayHeapAllocator> QueueofGreetingsArray;  // 0x308
    NiPointer<BGSAttackData> spAttackData;  // 0x320
    NiPoint3 LocationOffsetByWaterPoint;  // 0x328
    BGSSoundOutput * pOutputModel;  // 0x338
    unsigned int uiActivateTopicID;  // 0x340
    float fDistanceSqFromPlayer;  // 0x344
    NiPoint3 DeathForceDirection;  // 0x348
    float fDeathForce;  // 0x354
    float fStaggerDirection;  // 0x358
    float fStaggerMagnitude;  // 0x35c
    float fLastAngleToCamera;  // 0x360
    float fTalkTimer;  // 0x364
    float fDetectListTimer;  // 0x368
    float fIdleChatterTimer;  // 0x36c
    float fClearTalkToListTimer;  // 0x370
    float fMaxAlpha;  // 0x374
    float fPackageEvalTimer;  // 0x378
    float fUseItemTimer;  // 0x37c
    float fProcedureEvalTimer;  // 0x380
    float fCheckToTalkTimer;  // 0x384
    unsigned int uiRandomEventID;  // 0x388
    NiNode * pNode;  // 0x390
    float fDelayTimer;  // 0x398
    float fDistanceMoved;  // 0x39c
    float fTurnTime;  // 0x3a0
    float fEvaluateAcquireTimer;  // 0x3a4
    short iLastDetection;  // 0x3a8
    NiPoint3 LeftWeaponLastPos;  // 0x3ac
    NiPoint3 RightWeaponLastPos;  // 0x3b8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGreetActor;  // 0x3c4
    float fSoundDelay;  // 0x3c8
    BSSoundHandle SoundHandle[2];  // 0x3cc
    float fGreetingTimer;  // 0x3dc
    float fExclusiveTimer;  // 0x3e0
    float fIdleTimer;  // 0x3e4
    float fDetectGreetTimer;  // 0x3e8
    float fBreathTimer;  // 0x3ec
    float fVoiceTimer;  // 0x3f0
    float fDyingTimer;  // 0x3f4
    float fAwarePlayerTimer;  // 0x3f8
    float fHelloTimer;  // 0x3fc
    TESTopicInfo * pLastGreeting;  // 0x400
    TESTopicInfo * pNextGreeting;  // 0x408
    TESIdleForm * pIdleToPlay;  // 0x410
    TESIdleForm * pTalkIdle;  // 0x418
    BSFixedString LoadingDynamicIdleFilename;  // 0x420
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;  // 0x428
    TESPackage * pCommandPackage;  // 0x430
    DialogueItem * pGreetTopic;  // 0x438
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDialogTarget;  // 0x440
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hFaceGenGeomHandle;  // 0x448
    float fScriptPackageEndTime;  // 0x450
    const ActorValueInfo * pLastCrippleValue;  // 0x458
    float fHealthBarAlphaValue;  // 0x460
    NiPointer<NiBillboardNode> spHealthBarNode;  // 0x468
    float fActorHealthPercentage;  // 0x470
    float fHealthBarEmittanceValue;  // 0x474
    int iNumberGuardsPursuing;  // 0x478
    float fReEquipArmorTimer;  // 0x47c
    BSSimpleList<SpellItem *> * pLeveledSpellList;  // 0x480
    float fDetectionModifier;  // 0x488
    float fDetectionModifierTimer;  // 0x48c
    float fLightLevel;  // 0x490
    float fSceneHeadTrackTimer;  // 0x494
    float fPCapVoiceFailsafeTimer;  // 0x498
    AITimeStamp fLightLevelTimeStamp;  // 0x49c
    BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipSynchAnim;  // 0x4a0
    float fLipTime;  // 0x4a8
    float fActivateDoorFailedTimer;  // 0x4ac
    unsigned int iDetectionCounter;  // 0x4b0
    DetectionEvent * pActorsGeneratedDetectionEvent;  // 0x4b8
    NiPointer<StandardDetectionListener> spDetectionListener;  // 0x4c0
    AITimer UpdateDetectionTimer;  // 0x4c8
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x4d0
    BSTSmallArray<DEFAULT_OBJECT, 2> QueuedActionA;  // 0x4d8
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> QueuedAdjustmentA;  // 0x4f0
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> LastQueuedAdjustmentA;  // 0x508
    NiPoint3 nipAnimationDelta;  // 0x520
    NiPoint3 AnimationAngleMod;  // 0x52c
    float fAnimationUpdateDeltaTime;  // 0x538
    float fAbsorbVisualTimer;  // 0x53c
    float fHitReactionTimer;  // 0x540
    float fHoldFaceTimer;  // 0x544
    float fTryTalkIdleTimer;  // 0x548
    unsigned short uiTryTalk;  // 0x54c
    Crime * pCrimeToReactTo;  // 0x550
    char cLastTurnDir;  // 0x558
    char cLastTurn;  // 0x559
    unsigned char ucTracerCounter;  // 0x55a
    COMMAND_TYPE eCommandType;  // 0x55c
    TESForm * pRetrieveTarget;  // 0x560
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hQueuedDialogueTarget;  // 0x568
    bool bProcessGreetSayTo;  // 0x56c
    bool bCheckDeadTalk;  // 0x56d
    bool bSkippedUpdate;  // 0x56e
    bool bAutomaticFireAtLeastOne;  // 0x56f
    bool bGreetingFlag;  // 0x570
    bool bPickNewIdle;  // 0x571
    bool bSkipVoiceEndIdleStop;  // 0x572
    bool bWeaponAlertDrawn;  // 0x573
    bool bDialoguewithPlayer;  // 0x574
    bool bInCommandState;  // 0x575
    bool bInWorkShopCommandState;  // 0x576
    bool bContinuingPackageforPC;  // 0x577
    bool bActivateAnim;  // 0x578
    bool bStop;  // 0x579
    bool bUnequippedArmorToSwim;  // 0x57a
    bool bAllowForceReadyWeapon;  // 0x57b
    bool bActivateReady;  // 0x57c
    bool bDualCasting;  // 0x57d
    bool bPlantedExplosive;  // 0x57e
    bool bApproachingAutoTeleportDoor;  // 0x57f
    bool bAllowDeathForce;  // 0x580
    bool bArrested;  // 0x581
    bool bForceGreeting;  // 0x582
    bool bQueuedActivation;  // 0x583
    bool bIsDoingSayTo;  // 0x584
    bool bHiding;  // 0x585
    bool bStopShoutAudioManually;  // 0x586
    bool bFarGeometry;  // 0x587
    bool bProcedureDoesEquip;  // 0x588
    bool bForceRotate;  // 0x589
    bool bSpeakingDeathLine;  // 0x58a
    bool bFistsDrawn;  // 0x58b
    bool bFreezeGraphLocomotionChannels;  // 0x58c
    bool bFreezeGraphLocomotionEvents;  // 0x58d
    bool bLastGraphAllowRotation;  // 0x58e
    bool bLastGraphDriven;  // 0x58f
    bool bActivateDoor;  // 0x590
    bool bStartedDialogue;  // 0x591
    bool bStartingAggroRadius;  // 0x592
    bool bPlayerActivated;  // 0x593
    bool bItemEquipQueued;  // 0x594
    bool bDoingCommand;  // 0x595
    bool bpCapLineFired;  // 0x596
    bool bUpdateMovmentTypeCacheQueued;  // 0x597
    bool bHasGreetingIdleChatterTicket;  // 0x598
    bool bProcessingForceEquip;  // 0x599
    bool bpCapLinePlaying;  // 0x59a
    bool bFaceGenLoadPending;  // 0x59b
    bool bDonotInterruptAnimation;  // 0x59c
    bool bDialogueInterruptQueued;  // 0x59d
    bool bpCapLineFailed;  // 0x59e
    bool bPathingRequestQuickTurn;  // 0x59f
};

namespace `anonymous-namespace' {

struct HandlePlayerPerspectiveSwitchForEyeTracking : public BSTEventSink<FirstThirdPersonSwitch::Event> {
    HandlePlayerPerspectiveSwitchForEyeTracking();
    virtual BSEventNotifyControl ProcessEvent(const FirstThirdPersonSwitch::Event &, BSTEventSource<FirstThirdPersonSwitch::Event> *);
};

struct RandomDialogueStoryEventProcessor : public BSTEventSink<BGSEventProcessedEvent> {
    struct VisitHighProcesses {
        VisitHighProcesses(unsigned int, bool);
        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
        unsigned int uiEventID;  // 0x0
        bool bStartedQuest;  // 0x4
    };
    RandomDialogueStoryEventProcessor();
    virtual BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent &, BSTEventSource<BGSEventProcessedEvent> *);
    bool bRegistered;  // 0x8
};

class FindActorsToRespondCrimeAlarmVisitor {
    FindActorsToRespondCrimeAlarmVisitor(const `anonymous-namespace'::FindActorsToRespondCrimeAlarmVisitor &);
public:
    FindActorsToRespondCrimeAlarmVisitor(Actor &, Crime &, BSScrapArray<TESObjectREFR *> &);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &);
private:
    `anonymous-namespace'::FindActorsToRespondCrimeAlarmVisitor & operator=(const `anonymous-namespace'::FindActorsToRespondCrimeAlarmVisitor &);
    Actor & rActor;  // 0x0
    Crime & rCrime;  // 0x8
    BSScrapArray<TESObjectREFR *> & rDoorsA;  // 0x10
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spCriminal;  // 0x18
    bool bReported;  // 0x20
};

struct PendingTrack {
    Actor * pActor;  // 0x0
    MiddleHighProcessData * pData;  // 0x8
    NiPoint3 TargetLocation;  // 0x10
};

struct FindSortedActorKnowledgeFunctor {
    int operator()(unsigned int, const BSTTuple<unsigned int, NiPointer<ActorKnowledge> > &) const;
};

struct AttractData {
    AttractData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, const BGSKeyword *);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
    const BGSKeyword * pKeyword;  // 0x8
};

}  // namespace `anonymous-namespace'
