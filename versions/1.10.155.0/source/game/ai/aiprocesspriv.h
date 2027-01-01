#pragma once
#include <limits.h>
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/gameenums.h"
#include "game/magic/magictarget.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/packagedefs.h"

class AIProcess;
class Actor;
class BSAnimationGraphManager;
class BSAnimationGraphVariableCache;
class BSClothExtraData;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSFixedString;
class BSLightingShaderProperty;
class BSTArrayHeapAllocator;
class EquippedItem;
class ExtraDataList;
class HitData;
class IAnimationStanceData;
class MagicItem;
class NiAVObject;
class NiNode;
class QueuedFile;
class QueuedItem;
class TESBoundObject;
class TESFaction;
class TESIdleForm;
class TESObjectREFR;
class TESObjectWEAP;
class bhkCharacterController;
class bhkNPCollisionObject;
class bhkRagdollPenetrationUtil;
struct AIPerkData;
struct ActorInventoryEvent;
struct CommandedActorData;
struct DeferredHideLimb;
struct ObjectstoAcquire;
struct SubGraphIdleRootData;
struct SubgraphHandle;
template <class T, class U, class V, template <class> class W> class BSResponse;
template <class T, class U> struct BSTTuple;
template <class T> class AnimationStanceNodeLocationData;
template <class T> class DoNothingUnhandledPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

struct ObjectstoAcquire {
    ObjectstoAcquire(const ObjectstoAcquire &arOther)
        : hRef(arOther.hRef), pObject(arOther.pObject), iamount(arOther.iamount), iWantValue(arOther.iWantValue), spExtra(arOther.spExtra), eType(arOther.eType),
          bSteal(arOther.bSteal), bKill(arOther.bKill) {}
    ObjectstoAcquire() {
        hRef = BSPointerHandle<TESObjectREFR>();
        pObject = 0;
        bSteal = false;
        bKill = false;
        iamount = 0;
        eType = static_cast<ACQUIRE_TYPE>(-1);
        iWantValue = INT_MAX;
    }

    ~ObjectstoAcquire() {}
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
    TESBoundObject * pObject;  // 0x8
    int iamount;  // 0x10
    int iWantValue;  // 0x14
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;  // 0x18
    ACQUIRE_TYPE eType;  // 0x20
    bool bSteal;  // 0x24
    bool bKill;  // 0x25
};

struct EvaluateForAcquire_Results {
    EvaluateForAcquire_Results()
        : pActor(0), pProcess(0), eFormType(static_cast<PACKAGE_OBJECT_TYPE>(0)), pObjecttoAcquire(0), pFactionToAcquire(0) {}
    Actor * pActor;  // 0x0
    AIProcess * pProcess;  // 0x8
    PACKAGE_OBJECT_TYPE eFormType;  // 0x10
    TESBoundObject * pObjecttoAcquire;  // 0x18
    TESFaction * pFactionToAcquire;  // 0x20
    BSScrapArray<ObjectstoAcquire> resultsA;  // 0x28
};

struct MiddleLowProcessData {
    MiddleLowProcessData() : iHourPackageEvaluated(0) {}
    int iHourPackageEvaluated;  // 0x0
};

struct SubGraphIdleRootData {
    SubGraphIdleRootData(const SubgraphIdentifier & arSubGraphID, const BSFixedString & arIdleRoot, bool abForFirstPerson) :
        SubGraphID(arSubGraphID),
        IdleRootName(arIdleRoot),
        cCount(0),
        cActiveCount(0),
        bForFirstPerson(abForFirstPerson) {
    }
    SubgraphIdentifier SubGraphID;  // 0x0
    BSFixedString IdleRootName;  // 0x8
    unsigned char cCount;  // 0x10
    unsigned char cActiveCount;  // 0x11
    bool bForFirstPerson;  // 0x12
};

struct MiddleHighProcessData {
    MiddleHighProcessData();
    ~MiddleHighProcessData();
    static BSSimpleList<TESObjectREFR *> DoorRefListCrime;
    BSTEventSource<ActorInventoryEvent> InventoryEventSource;  // 0x0
    NiPointer<bhkNPCollisionObject> spPoseBound;  // 0x58
    ActorPackage RunOncePackage;  // 0x60
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> DeadDetectList;  // 0x90
    BSSimpleList<TESObjectREFR *> RefListChairBed;  // 0xa8
    NiPoint3 Rotation;  // 0xb8
    NiPoint3 RotationSpeed;  // 0xc4
    NiPoint3 ActorMountPosition;  // 0xd0
    NiPoint3 FurniturePathPoint;  // 0xdc
    NiPoint3 lastSeenPosition;  // 0xe8
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBleedoutAttacker;  // 0xf4
    MagicSystem::WardState eWardState;  // 0xf8
    BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount> spAnimResponse;  // 0x100
    BSTArray<CommandedActorData, BSTArrayHeapAllocator> CommandedActorsA;  // 0x108
    NiNode * pDamageRootNode[26];  // 0x120
    NiNode * pWeaponBone;  // 0x1f0
    NiAVObject * pHeadNode;  // 0x1f8
    NiAVObject * pTorsoNode;  // 0x200
    NiAVObject * pFaceTargetSourceNode;  // 0x208
    BSFaceGenNiNode * pFaceNodeSkinned;  // 0x210
    NiPointer<BSLightingShaderProperty> pLightingProperty;  // 0x218
    QueuedItem * pListItemstoEquipUnequip;  // 0x220
    HitData * pLastHitData;  // 0x228
    DeferredHideLimb * pHeadDeferredHideLimb;  // 0x230
    ActiveEffectList ActiveEffects;  // 0x238
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;  // 0x258
    BSAnimationGraphVariableCache * pAnimationVariableCache;  // 0x260
    BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> SubGraphIdleManagerRootA;  // 0x268
    BSSpinLock EquippedItemsLock;  // 0x280
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;  // 0x288
    BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> ClothExtraDataCacheA;  // 0x2a0
    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA;  // 0x2b8
    BSTSmallArray<SubgraphIdentifier, 2> CurrentDefaultSubGraphID;  // 0x2d0
    BSTSmallArray<SubgraphIdentifier, 2> RequestedDefaultSubGraphID;  // 0x2f0
    BSTSmallArray<SubgraphIdentifier, 2> CurrentWeaponSubGraphID;  // 0x310
    BSTSmallArray<SubgraphIdentifier, 2> RequestedWeaponSubGraphID;  // 0x330
    BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spStanceData;  // 0x350
    BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> NodeLocationArray;  // 0x358
    float fStanceHeightArray[6][2];  // 0x370
    float fHeadHeightOffset;  // 0x3a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentFurniture;  // 0x3a4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture;  // 0x3a8
    TESIdleForm * pCurrentIdle;  // 0x3b0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandingActor;  // 0x3b8
    const TESIdleForm * pFurnitureIdle;  // 0x3c0
    BSFaceGenAnimationData * pFaceAnimationData;  // 0x3c8
    MagicItem * pCurrentPackageSpell;  // 0x3d0
    TESObjectWEAP * pLastBoundWeapon;  // 0x3d8
    NiPointer<bhkCharacterController> spCharController;  // 0x3e0
    BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> spPenetrationDetectUtil;  // 0x3e8
    NiPointer<QueuedFile> spBodyPartPreload;  // 0x3f0
    TESIdleForm * pLastIdlePlayed;  // 0x3f8
    AIPerkData * pPerkData;  // 0x400
    NiPoint3 LookAtLocation;  // 0x408
    float fPursueTimer;  // 0x414
    float fFurnitureAngle;  // 0x418
    float fFurnitureEntryFootstepDeltaTarget;  // 0x41c
    float fPackageIdleTimer;  // 0x420
    float fEquippedWeight;  // 0x424
    float fDesiredSpeed;  // 0x428
    float fAnimationSpeed;  // 0x42c
    float fBleedoutTimer;  // 0x430
    float fBleedoutRate;  // 0x434
    float fBleedoutMaxHealth;  // 0x438
    float fMaxWardPower;  // 0x43c
    float fAnimGraphEventTimeout;  // 0x440
    float fTorchEvalTimer;  // 0x444
    float fAlphaMult;  // 0x448
    float fScriptRefractPower;  // 0x44c
    float fSleepingTimer;  // 0x450
    float fDeferredKillTimer;  // 0x454
    float fKillMoveTimer;  // 0x458
    float fStaggerTimer;  // 0x45c
    float fMountDismountSafetyTimer;  // 0x460
    AITimeStamp RangeWaypointIdleTimer;  // 0x464
    int iPackageIdleNumber;  // 0x468
    int iReservationSlot;  // 0x46c
    SubgraphIdentifier CurrentFurnitureSubgraphID;  // 0x470
    unsigned int iCurrentFurnitureMarkerId;  // 0x478
    unsigned int iOccupiedFurnitureMarkerId;  // 0x47c
    unsigned __int64 uiNextExtraArrow3DUpdate;  // 0x480
    unsigned int uiDeferredKill;  // 0x488
    unsigned int uiFlareFlags;  // 0x48c
    PACKAGE_OBJECT_TYPE eUseItem;  // 0x490
    short iAnimActionSuccess;  // 0x494
    unsigned short usUpdate3DModel;  // 0x496
    unsigned char ucWeaponCullCounter;  // 0x498
    ArchetypePendingChangeType eArchetypeChangeType;  // 0x499
    bool bAnimWeaponCull;  // 0x49a
    bool bAimingTarget;  // 0x49b
    bool bDoneClothesChange;  // 0x49c
    bool bPickPackIdle;  // 0x49d
    bool bDoneOnce;  // 0x49e
    bool bRefreshFlareFlags;  // 0x49f
    bool bPickPocketed;  // 0x4a0
    bool bSummonedCreature;  // 0x4a1
    bool bForceNextUpdate;  // 0x4a2
    bool bPlayedBeginIdles;  // 0x4a3
    bool bPlayedEndIdles;  // 0x4a4
    bool bQuickPlacement;  // 0x4a5
    bool bBeenAttacked;  // 0x4a6
    bool bAlwaysHit;  // 0x4a7
    bool bDoNoDamage;  // 0x4a8
    bool bSoulTrapped;  // 0x4a9
    bool bLookAt;  // 0x4aa
    bool bEating;  // 0x4ab
    bool bCalcLight;  // 0x4ac
    bool bPreventCombat;  // 0x4ad
    bool bDyingFromBleedout;  // 0x4ae
    bool bFleeing;  // 0x4af
    bool bInstantGetOut;  // 0x4b0
    bool bHostileGuard;  // 0x4b1
    bool bStopIdleFailed;  // 0x4b2
    bool bKillQueued;  // 0x4b3
    bool bRagdollInstant;  // 0x4b4
    bool bScriptDeferredKill;  // 0x4b5
    bool bFurnitureEntryLeftFootFirst;  // 0x4b6
    bool bFurnitureAnimationPlayed;  // 0x4b7
    bool bQueuedInstantInteractionAnimation;  // 0x4b8
    bool bQueuedModifyInitialAnimationPose;  // 0x4b9
    bool bAvoidPlayer;  // 0x4ba
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;  // 0x4bb
};
