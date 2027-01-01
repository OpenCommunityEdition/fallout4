#pragma once
#include "bsanimation/bsanimationupdatedata.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanagerdef.h"
#include "bspathfinding/imovementstate.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "game/ai/actorstate.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/aitimer.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/gameenums.h"
#include "game/magic/magictarget.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/packagedefs.h"
#include "shared/formcomponents/tesaiform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/character/tesanimgroupdef.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class AIProcess;
class ActiveEffect;
class ActiveEffectList;
class Actor;
class ActorKnowledge;
class ActorMagicCaster;
class ActorMover;
class ActorStance;
class ActorValueInfo;
class ActorValueOwner;
class AimModel;
class AlchemyItem;
class BGSAction;
class BGSAnimationSequencer;
class BGSAttackData;
class BGSAttackDataMap;
class BGSBodyPart;
class BGSBodyPartData;
class BGSDamageType;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSMaterialType;
class BGSObjectInstance;
class BGSOutfit;
class BGSPerk;
class BGSPerkEntry;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSTextureSet;
class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BSFaceGenNiNode;
class BSFixedString;
class BSPathingAvoidNodeArray;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSSoundHandle;
class BSTransformDeltaEvent;
class BShkbAnimationGraph;
class BipedAnim;
class CFilter;
class CombatController;
class CombatGroup;
class CombatPathMovementMessage;
class Crime;
class DetectionLevels;
class DetectionListener;
class DetectionState;
class DialogueResponse;
class EffectItem;
class EnchantmentItem;
class ExtraDataList;
class HitData;
class IAIWorldLocation;
class IKeywordFormBase;
class IMovementParameters;
class IPackageDataAIWorldLocationHandle;
class MagicCaster;
class MagicItem;
class MovementControllerNPC;
class MovementMessage;
class MovementMessageActivateDoor;
class MovementMessageActorCollision;
class MovementMessageApproachingDoor;
class MovementMessageBlocked;
class MovementMessageFreezeDirection;
class MovementMessageJump;
class MovementMessageNewPath;
class MovementMessagePathCleared;
class MovementMessagePathComplete;
class MovementMessagePathFailed;
class MovementMessagePlayIdle;
class MovementMessageSetStaticPath;
class MovementMessageUpdateRequestImmediate;
class MovementMessageWarpToLocation;
class MovementMessageWarpToMultiple;
class NiAVObject;
class NiMatrix3;
class NiNode;
class NiPoint2;
class NiPoint3A;
class NiTransform;
class PackageLocation;
class PackageTarget;
class PathingRequestClosePoint;
class PathingRequestFlee;
class PathingRequestHide;
class PathingRequestLOS;
class PathingRequestSafeStraightLine;
class PerkEntryVisitor;
class PerkRankVisitor;
class Perks;
class Projectile;
class RefrInteraction;
class ShadowSceneNode;
class SpellItem;
class TBO_InstanceData;
class TESActorBase;
class TESAmmo;
class TESBoundObject;
class TESClass;
class TESCombatStyle;
class TESFaction;
class TESForm;
class TESIdleForm;
class TESNPC;
class TESObjectARMO;
class TESObjectCELL;
class TESObjectLIGH;
class TESObjectREFR;
class TESPackage;
class TESRace;
class TESTopic;
class TESTopicInfo;
class TESWorldSpace;
class TargetEntry;
class TrapData;
class TrapEntry;
class TrespassPackage;
class bhkCharacterController;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
class bhkRagdollPenetrationUtil;
class hkVector4f;
struct ActorCPMEvent;
struct ActorInventoryEvent;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
struct BGSBehaviorRootData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct CastPowerItem;
struct DetectionData;
struct DistanceFromPointToPathInfo;
struct IDLE_REPLAY_DELAY;
struct IdleResultMovementData;
struct MovementTweenerOutputData;
struct ObjectEquipParams;
struct PackageDating;
struct SubgraphIdentifier;
struct hknpBodyId;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BGSObjectInstanceT;
template <class T> class BSPointerHandleSmartPointer;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
template <int T> class BSStaticStringT;
namespace AttachReference { struct Event; }
namespace BGSInventoryListEvent { struct Event; }
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace InteractionUtils { struct InteractionCombatData; }
namespace InventoryInterface { class Handle; }
namespace Movement { struct MaxSpeeds; struct TypeData; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; struct PerkValueChangedEvent; }

struct ActorMotionFeedbackData {
    NiPoint3 DesiredWorldDelta;  // 0x0
    NiPoint3 ActualWorldDelta;  // 0xc
    float fPreviousSpeed;  // 0x18
    float fPreviousDirection;  // 0x1c
    float fCurrentHeading;  // 0x20
};

struct ActorMotionFeedbackOutput {
    ActorMotionFeedbackOutput() : fSpeed(0.0f), fDirection(0.0f) {}
    float fSpeed;  // 0x0
    float fDirection;  // 0x4
};

struct ActorInventoryEvent {
private:
    ActorInventoryEvent(const ActorInventoryEvent &);
public:
    ActorInventoryEvent(INVENTORY_EVENT aeEvent, BGSEquipIndex aEquipIndex) : eEvent(aeEvent), EquipIndex(aEquipIndex) {}
private:
    ActorInventoryEvent & operator=(const ActorInventoryEvent &);
public:
    const INVENTORY_EVENT eEvent;  // 0x0
    BGSEquipIndex EquipIndex;  // 0x4
};

namespace ActorItemEquipped {

struct Event {
    Event(const TESBoundObject * apItem, const Actor * apBy) : pItem(apItem), pEquipper(apBy) {}
    const TESBoundObject * pItem;  // 0x0
    const Actor * pEquipper;  // 0x8
};

}  // namespace ActorItemEquipped

namespace ActorKill {

struct Event {
    Event(const Actor * apKiller, const Actor * apVictim) : pKiller(apKiller), pVictim(apVictim) {}
    const Actor * pKiller;  // 0x0
    const Actor * pVictim;  // 0x8
};

}  // namespace ActorKill

namespace Bleedout {

struct Event {
    Event(Actor * apBleeder) : pActorBleedingOut(apBleeder) {}
    Actor * pActorBleedingOut;  // 0x0
};

}  // namespace Bleedout

namespace ContractedDisease {

struct Event {
};

}  // namespace ContractedDisease

namespace AssaultCrime {

struct Event {
};

}  // namespace AssaultCrime

namespace MurderCrime {

struct Event {
};

}  // namespace MurderCrime

namespace GrandTheftHorse {

struct Event {
};

}  // namespace GrandTheftHorse

namespace CriticalHitEvent {

struct Event {
    Event(const Actor * apAttacker, const TESObjectWEAP * apWeapon, bool abSneakAttack) :
        pAttacker(apAttacker),
        pWeapon(apWeapon),
        bSneakAttack(abSneakAttack) {
    }
    const Actor * pAttacker;  // 0x0
    const TESObjectWEAP * pWeapon;  // 0x8
    bool bSneakAttack;  // 0x10
};

}  // namespace CriticalHitEvent

namespace DisarmedEvent {

struct Event {
    Event(const Actor * apAttacker, const Actor * apVictim) : pAttacker(apAttacker), pVictim(apVictim) {}
    const Actor * pAttacker;  // 0x0
    const Actor * pVictim;  // 0x8
};

}  // namespace DisarmedEvent

namespace SoulsTrapped {

struct Event {
    Event(const Actor * apCaster, const Actor * apVictim) : pCaster(apCaster), pVictim(apVictim) {}
    const Actor * pCaster;  // 0x0
    const Actor * pVictim;  // 0x8
};

}  // namespace SoulsTrapped

namespace DragonSoulGained {

struct Event {
    Event() {}
};

}  // namespace DragonSoulGained

namespace SpellsLearned {

struct Event {
    Event() {}
};

}  // namespace SpellsLearned

namespace FactionRankChange {

struct Event {
    Event(const Actor * apActor, const TESFaction * apFaction, char acNewRank) :
        pActor(apActor),
        pFaction(apFaction),
        cNewRank(acNewRank) {
    }
    const Actor * pActor;  // 0x0
    const TESFaction * pFaction;  // 0x8
    char cNewRank;  // 0x10
};

}  // namespace FactionRankChange

namespace AttachReference {

struct Event {
private:
    Event(const AttachReference::Event & arActor);
public:
    Event(const TESObjectREFR & arActor) : rActor(arActor) {}
private:
    AttachReference::Event & operator=(const AttachReference::Event &);
public:
    const TESObjectREFR & rActor;  // 0x0
};

}  // namespace AttachReference

namespace BSDismember {

struct LimbInput {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    NiPointer<NiNode> spTargetBone;  // 0x8
    const ActorValueInfo * pDismemberLocation;  // 0x10
    BGSObjectInstance DismemberObject;  // 0x18
    BGSBodyPartDefs::LIMB_ENUM eLimb;  // 0x28
    BGSBodyPartDefs::CAUSE_OF_DEATH eDismemberCause;  // 0x2c
    float afOffset;  // 0x30
    bool bNoBodyStump;  // 0x34
    bool bBodyBloodSpray;  // 0x35
    bool bSpawnEffects;  // 0x36
    bool bExplode;  // 0x37
    bool bExplodeImmediate;  // 0x38
    bool bBloodyMess;  // 0x39
};

}  // namespace BSDismember

namespace PerkValueEvents {

struct PerkValueChangedEvent {
private:
    PerkValueChangedEvent(const PerkValueEvents::PerkValueChangedEvent &);
public:
    PerkValueChangedEvent(PerkValueEvents::Type aChangeType, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aOwner, BGSPerk *apPerk, unsigned char acRank)
        : ChangeType(aChangeType), hOwner(aOwner), pPerk(apPerk), cRank(acRank) {}
private:
    PerkValueEvents::PerkValueChangedEvent & operator=(const PerkValueEvents::PerkValueChangedEvent &);
public:
    PerkValueEvents::Type ChangeType;  // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x4
    BGSPerk * pPerk;  // 0x8
    unsigned char cRank;  // 0x10
};

struct PerkEntryUpdatedEvent {
private:
    PerkEntryUpdatedEvent(const PerkValueEvents::PerkEntryUpdatedEvent &);
public:
    PerkEntryUpdatedEvent(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aOwner, const BGSPerkEntry * apPerkEntry)
        : hOwner(aOwner), pPerkEntry(apPerkEntry) {}
private:
    PerkValueEvents::PerkEntryUpdatedEvent & operator=(const PerkValueEvents::PerkEntryUpdatedEvent &);
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x0
    const BGSPerkEntry * pPerkEntry;  // 0x8
};

}  // namespace PerkValueEvents

struct ActorCPMEvent {
    ActorCPMEvent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahEvtSrc) : hevtSrc(ahEvtSrc) {}
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hevtSrc;  // 0x0
};

namespace PowerArmor {

bool QActorInPowerArmor(const Actor &arActor);

}  // namespace PowerArmor

class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent> {
public:
    struct RagdollInstantData {
        RagdollInstantData()
            : pTarget(0), bChangeMotionOnAttachments(false), bSetUnlockedBoneConstraintsEnabled(false), bWarnOnFailure(true) {}
        TESObjectREFR * pTarget;  // 0x0
        bool bChangeMotionOnAttachments;  // 0x8
        bool bSetUnlockedBoneConstraintsEnabled;  // 0x9
        bool bWarnOnFailure;  // 0xa
    };
    class ForEachSpellVisitor {
    public:
        virtual ~ForEachSpellVisitor() {}
        virtual BSContainer::ForEachResult operator()(SpellItem &) = 0;
    };
    enum BOOL_BITS {
        BOOL_DELAY_UPDATE_SCENEGRAPH = 1,
        BOOL_PROCESS_ME,
        BOOL_MURDER_ALARM = 4,
        BOOL_HAS_SCENE_EXTRA = 8,
        BOOL_HEADING_FIXED = 16,
        BOOL_SPEAKING_DONE = 32,
        BOOL_IGNORE_CHANGE_ANIMATION_CALL = 64,
        BOOL_SOUND_FILE_DONE = 128,
        BOOL_VOICE_FILE_DONE = 256,
        BOOL_IN_TEMP_CHANGE_LIST = 512,
        BOOL_DO_NOT_RUN_SAY_TO_CALLBACK = 0x400,
        BOOL_DEAD_FLAG = 0x800,
        BOOL_FORCE_GREETING_PLAYER = 0x1000,
        BOOL_FORCE_UPDATE_QUEST_TARGET = 0x2000,
        BOOL_SEARCHING_IN_COMBAT = 0x4000,
        BOOL_ATTACK_ON_NEXT_THEFT = 0x8000,
        BOOL_EVP_BUFFERED = 0x10000,
        BOOL_RESET_AI = 0x20000,
        BOOL_IN_WATER = 0x40000,
        BOOL_SWIMMING = 0x80000,
        BOOL_VOICE_PAUSED_BY_SCRIPT = 0x100000,
        BOOL_WAS_IN_FRUSTUM = 0x200000,
        BOOL_SHOULD_ROTATE_TO_TRACK = 0x400000,
        BOOL_SET_ON_DEATH = 0x800000,
        BOOL_DONOTPADVOICE = 0x1000000,
        BOOL_FOOT_IK_IN_RANGE = 0x2000000,
        BOOL_PLAYER_TEAMMATE = 0x4000000,
        BOOL_GIVE_PLAYER_XP = 0x8000000,
        BOOL_SOUND_CALLBACK_SUCCESS = 0x10000000,
        BOOL_USE_EMOTION = 0x20000000,
        BOOL_GUARD = 0x40000000,
        BOOL_PARALYZED = -2147483648,
    };
    enum BOOL_FLAGS {
        BOOL_SCENE_PACKAGE,
        BOOL_IS_A_MOUNT,
        BOOL_IS_MOUNT_POINT_CLEAR,
        BOOL_IS_GETTING_ONOFF_MOUNT,
        BOOL_IN_RANDOM_SCENE,
        BOOL_NO_BLEEDOUT_RECOVERY,
        BOOL_IN_BLEEDOUT_ANIMATION,
        BOOL_CAN_DO_FAVOR,
        BOOL_SHOULD_ANIMGRAPH_UPDATE,
        BOOL_CAN_SPEAK_TO_ESSENTIAL_DOWN,
        BOOL_BRIBED_BY_PLAYER,
        BOOL_ANGRY_WITH_PLAYER,
        BOOL_TRESPASSING,
        BOOL_CAN_SPEAK,
        BOOL_IN_KILL_MOVE,
        BOOL_ATTACK_ON_SIGHT,
        BOOL_IS_COMMANDED_ACTOR,
        BOOL_FORCE_ONE_ANIMGRAPH_UPDATE,
        BOOL_ESSENTIAL,
        BOOL_PROTECTED,
        BOOL_ATTACKING_DISABLED,
        BOOL_CASTING_DISABLED,
        BOOL_SCENE_HEADTRACK_ROTATION,
        BOOL_FORCE_INC_MIN_BONE_UPDATE,
        BOOL_CRIME_SEARCH,
        BOOL_MOVING_INTO_LOADED_AREA,
        BOOL_DO_NOT_SHOW_0N_STEALTH_METER,
        BOOL_MOVEMENT_BLOCKED,
        BOOL_ALLOW_INSTANT_FURNITURE_POP_IN_PLAYER_CELL,
        BOOL_FORCE_ANIMGRAPH_UPDATE,
        BOOL_CHECK_ADD_EFFECT_DUAL_CAST,
        BOOL_UNDERWATER,
    };
    enum BOOL_FLAGS2 {
        BOOL_SAYING_HELLO,
        BOOL_END_RESULT_RUN,
        BOOL_EVP_BUFFERED_UNTIL_3D_LOADED,
        BOOL_IN_DIALOGUE_SCENE_PLAYER,
        BOOL_HAS_HOLD_PACKAGE_SCENE,
        BOOL_CHARGEN_SKELETON,
        BOOL_HAS_INFO_START_SCENE_RUN,
        BOOL_FADING_VOICE,
        BOOL_DISABLE_NONCOMBAT_HEALRATE_BONUS,
        BOOL_ONLY_RUN_SCENE_PACKAGE,
        BOOL_DISABLE_QUEUED,
        BOOL_ON_WATER_NAVMESH,
        BOOL_SKIP_INVENTORY_RESET,
        BOOL_NO_COMMAND_SCENE_STATE,
        BOOL_EVAL_SCENE_STOP_COMBAT,
        BOOL_FLAGS2_SAVE_MASK = -33,
    };
    virtual void PlayPickUpSound(TESBoundObject * apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;
    virtual void SetAvoidanceDisabled(bool abTF);
    virtual void DrawWeaponMagicHands(bool abDraw);
    virtual void SetPosition(const NiPoint3 & arPos, bool abUpdateCharController);
    virtual void KillDying();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    virtual bool PutActorInChairBedQuick(TESObjectREFR * apFurniture, unsigned int auiIndex);
    virtual bool PutActorOnMountQuick();
    virtual void Update(float afDelta);
    virtual void UpdateNoAI(float);
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings(bhkCharacterController & arCharController);
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(float);
    virtual bool ShouldHandleEquipNow() const { return IsEquipReady(); }
    virtual void SetCrimeGoldValue(TESFaction *, bool, unsigned int);
    virtual unsigned int ModCrimeGoldValue(TESFaction *, bool, int);
    virtual void RemoveCrimeGoldValue(TESFaction *, bool, int);
    virtual unsigned int GetCrimeGoldValue(const TESFaction * apFaction) const;
    virtual void GoToPrison(TESFaction *, bool, bool) {}
    virtual void ServePrisonTime() {}
    virtual void PayFine(TESFaction *, bool, bool) {}
    virtual float GetCurrentEyeLevel() const;
    virtual void SetInDialoguewithPlayer(bool abFlag) {
        if (abFlag)
            uiMoreFlags |= BOOL_HAS_SCENE_EXTRA;
        else
            uiMoreFlags &= ~BOOL_HAS_SCENE_EXTRA;
    }
    virtual bool GetCannibal() { return false; }
    virtual void SetCannibal(bool) {}
    virtual bool GetVampireFeed() { return false; }
    virtual void SetVampireFeed(bool) {}
    virtual void InitiateVampireFeedPackage(Actor * apTarget, TESObjectREFR * apFurniture);
    virtual void InitiateCannibalPackage(Actor * apTarget);
    virtual float GetEyeHeading() const;
    virtual void GetEyeAngles(float & arfEyeHeading, float & arfEyeLooking) const;
    virtual void GetEyeVector(NiPoint3 &, NiPoint3 &, bool) const;
    virtual void SetRefraction(bool abEnable, float afRefractionPower);
    virtual float GetAcrobatics() const { return 1.0f; }
    virtual bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance &, BSTSmallArray<unsigned int, 4> *, int, const NiPoint3 *, const NiPoint3 *);
    virtual void PickUpObject(TESObjectREFR * apObjREFR, int aiCount, bool abPlayPickUpSounds);
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped, BGSEquipIndex aEquipIndex);
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped, BGSEquipIndex aEquipIndex);
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount);
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    virtual CombatGroup * GetCombatGroup() const;
    virtual void SetCombatGroup(CombatGroup * apGroup);
    virtual bool CheckValidTarget(TESObjectREFR & arRef) const;
    virtual bool InitiateDialogue(Actor * apTarget, PackageLocation * apPackLoc, PackageLocation * apPackSecondLoc);
    virtual void EndDialogue();
    virtual Actor * SetUpTalkingActivatorActor(Actor * apTarget, Actor *& aptalkingactivator);
    virtual void InitiateFlee(TESObjectREFR * apFleeRef, bool abrunonce, bool abknows, bool abCombatMode, TESObjectCELL * apcell, TESObjectREFR * apRef, float affleeFromDist, float affleeToDist);
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(TESPackage * apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
    virtual void UpdateAlpha();
    virtual void SetAlpha(float afNewAlpha);
    virtual float GetAlpha();
    virtual bool IsInCombat() const;
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual bool GetUsesAttackPercents() { return false; }
    virtual unsigned char GetPowerAttackPercent(POWER_ATTACK_TYPE) { return 0; }
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    virtual bool HasBeenAttacked();
    virtual void SetBeenAttacked(bool abFlag);
    virtual void UseSkill(const ActorValueInfo *, float, TESForm *);
    virtual bool IsAtPoint(const NiPoint3 & aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);
    virtual bool IsInFaction(const TESFaction * apFaction) const;
    virtual bool HasPerkEntries(unsigned char acEntryPoint) const;
    virtual void ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor & arVisitor) const;
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual bool IsPowerAttackCoolingDown() const;
    virtual void HandleHealthDamage(Actor * apAttacker, float afDamage);
    virtual bool QSpeakingDone() const { return !GetBit(BOOL_SPEAKING_DONE); }
    virtual void SetSpeakingDone(bool abDone) { SetBit(abDone, BOOL_SPEAKING_DONE); }
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;
    virtual void CreateMovementController();
    virtual bool ShouldPivotToFaceCamera() const;
    virtual BGSKeyword * GetSpeakingAnimArchType() { return pSpeakingAnimArchType; }
protected:
    virtual void KillImpl(Actor *, float, bool, bool);
    virtual void DoReparentWeapon(const TESObjectWEAP * apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
public:
    virtual bool DrinkPotion(AlchemyItem * apPotion, unsigned int auiStackID);
    virtual bool CheckCast(MagicItem * apSpell, bool abDualCast, MagicSystem::CannotCastReason * apReason);
    virtual void CheckTempModifiers() {}
    virtual void SetLastRiddenMount(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >) {}
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QLastRiddenMount() const { return BSPointerHandle<Actor>(); }
    virtual bool CalculateCachedOwnerIsUndead() const;
    virtual bool CalculateCachedOwnerIsNPC() const;
    virtual bool SetSneaking(bool abSneaking);
    virtual void ResetHavokPhysics();
protected:
    virtual bool ShouldDoCharacterUpdate() const { return true; }
    virtual bool GetAnimationCanBeInterpolated() const;
    virtual const BSFixedString & GetResponseString() const;
    virtual void ModifyMovementData(float, NiPoint3 &, NiPoint3 &);
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings(bhkCharacterController * apCharController);
    virtual bool ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData & arData, float afDelta, ActorMotionFeedbackOutput & arRetData);
    virtual bool UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput & arData);
    virtual void UpdateActor3DPosition();
    virtual void PrecacheData();
    virtual void WornArmorChanged(const BGSObjectInstance & arObject);
    virtual void ProcessTracking(float afDelta, NiAVObject * ap3d);
    virtual void CreateActorMover();
    virtual void DestroyActorMover();
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision &, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > &) const;
    virtual float CheckClampDamageModifier(const ActorValueInfo & arInfo, float afDelta);
    virtual void ValidateNewPath(const MovementMessageNewPath &);
    void SetField(unsigned int, unsigned int, unsigned int);
    unsigned int GetField(unsigned int, unsigned int) const;
    void SetBit(bool bVal, unsigned int uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned int uMask) const { return m_uFlags.GetBit(uMask); }
public:
    TESPackage * GetPackage();
    Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList);
    Actor(bool abAddToProcessList);
    virtual ~Actor();
    virtual void Predestroy();
    virtual NiAVObject * Load3D(bool abBackgroundLoading);
    virtual void Set3D(NiAVObject * apObject, bool abQueue3DTasks);
    NiAVObject * GetRoot3D() const;
    void ClearCached3DData();
    BGSBodyPartData * GetBodyPartData() const;
    NiNode * GetNodeFromBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword *> & arOutKeywordA, const TBO_InstanceData * apData) const;
    void RagdollInstant(const Actor::RagdollInstantData & arData);
    void FadeSkins(NiAVObject * apObj, float afAlpha);
    TESActorBase * GetActorBase() const;
    static Actor * FindActorOwner(TESFaction * apFaction);
    NiPoint3A GetUnderWaterLocationOnReference() const;
    const NiPoint3 & GetLocationOnActor() const;
    void OffsetLocationByWaterLevel(NiPoint3 & arLocation) const;
    void GetActorTransform(NiTransform & arOutTransform) const;
    NiPoint3 & GetActorRotation(NiPoint3 & arRotation) const;
    static NiMatrix3 & GetActorOrientation(const NiPoint3 & arRotation, NiMatrix3 & arOrientation);
    NiMatrix3 & GetActorOrientation(NiMatrix3 & arOrientation) const;
    char GetLastTurn();
    void SetLastTurn(char acVal);
    void InitLightingPropertyPtr(NiAVObject * apObject);
    BGSSoundDescriptorForm * GetPickUpSound(TESBoundObject * apBoundObj, bool abPickUp, bool abUse);
    void AddDeathItems();
    virtual bool SetDialoguewithPlayer(bool abFlag, bool abForceGreet, TESTopicInfo * apTopicInfo);
    void ForceGreetPlayer(TESTopicInfo * apinfo);
    TESTopicInfo * GetForceGreetTopic();
    bool CanUseIdle(TESIdleForm * apIdle) const;
    BSTSmallArray<IDLE_REPLAY_DELAY, 1> * GetReplayDelayArray();
    void UpdateAnimation_ReplayDelays();
    bool HasBlood();
    BGSTextureSet * GetBloodDecalTexture(BGSImpactDataSet * pWeaponImpactDataSet, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);
    const char * GetBloodSprayModel(BGSImpactDataSet * pWeaponImpactDataSet, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);
    BGSMaterialType * GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);
    bool BreathesUnderwater();
    bool BreathesAboveWater();
    bool CheckBreathTimer();
    void ClearWaterEffects();
    bool SwimsOnly() const;
    bool DoesSwim() const;
    bool DoesWalk() const;
    virtual bool DoesFloat() const;
    bool DoesFly() const;
    bool DoesStrafe();
    bool FightsInWater() const;
    bool GoesOverWater() const;
    bool AvoidsRoads() const;
    bool UsesLargeActorPathing() const;
    unsigned char GetTraversalFlags() const;
    bool IsQuadruped() const;
    bool CanFly() const;
    bool CanFlyHere() const;
    bool GetInjured() const;
    void SetInjured(bool abValue);
    bool GetRequiresIdleStop() const;
    bool HasNoRumors();
    void CalculateEssentialProtected();
    bool GetEssential(bool abIncludeProtected) const;
    bool GetProtected() const;
    bool CanKillMe(Actor * apActor) const;
    bool QHeadingFixed() const { return GetBit(BOOL_HEADING_FIXED); }
    void SetHeadingFixed(bool abFlag) { SetBit(abFlag, BOOL_HEADING_FIXED); }
    bool GetHeadingFixed() const;
    void SetHeading(TESObjectREFR * afAngle);
    void SetHeading(float afAngle);
    void ModHeading(float afModAngle);
    bool QDoubleGravity();
    bool IsRunning() const;
    bool CanRun() const;
    void ResetConditionPreventsRun();

    bool IsSneaking() const {
        return GetStance() == STANCE_SNEAKING && (!GetSwimming() || PowerArmor::QActorInPowerArmor(*this)) && !IsOnMount();
    }

    void StopSneaking();
    void StopSprinting();
    bool IsFightingOrAlarmed() const;
    bool IsAllowedToSwim() const;
    bool ShouldSwimAtSurface() const;
    bool CanWarpOnPathFailure() const;
    bool IsAllowedToFall();
    bool IsWaiting();
    bool IsEating();
    bool IsJumping();
    bool IsFalling();
    bool IsSurfacing();
    bool IsOnMovingObject(bool aCheckMinimumSpeed) const;
    bool ShouldSkipFallOutBehavior(FALLOUT_BEHAVIORS aeFalloutType);
    bool IsActoraGuard() const { return GetBit(BOOL_GUARD); }
    void SetActorGuard(bool abGuard) { SetBit(abGuard, BOOL_GUARD); }
    virtual BGSScene * GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene * apScene);
    bool GetHasSceneExtra() const { return GetBit(BOOL_HAS_SCENE_EXTRA); }
    void SetHasSceneExtra(bool abFlags) { SetBit(abFlags, BOOL_HAS_SCENE_EXTRA); }
    bool QRunningScenePackage() const { return GetFlag(BOOL_SCENE_PACKAGE); }
    void SetRunningScenePackage(bool abScenePack) {
        if (abScenePack)
            uiFlags |= BOOL_DELAY_UPDATE_SCENEGRAPH;
        else
            uiFlags &= ~BOOL_DELAY_UPDATE_SCENEGRAPH;
    }
    bool CalculateIsFacingActor(TESObjectREFR * apTarget) const;
    bool QNoBleedoutRecovery() const { return GetFlag(BOOL_NO_BLEEDOUT_RECOVERY); }
    void SetNoBleedoutRecovery(bool abVal);
    bool QNeedBleedOutAnimation() const { return GetFlag(BOOL_IN_BLEEDOUT_ANIMATION); }
    void SetNeedBleedOutAnimation(bool abVal) {
        if (abVal)
            uiFlags |= BOOL_IGNORE_CHANGE_ANIMATION_CALL;
        else
            uiFlags &= ~BOOL_IGNORE_CHANGE_ANIMATION_CALL;
    }
    bool GetDeadFlag() const { return GetBit(BOOL_DEAD_FLAG); }
    void SetDeadFlag(bool abFlags) { SetBit(abFlags, BOOL_DEAD_FLAG); }
    bool GetIntimidatedbyPlayer();
    void SetIntimidatedbyPlayer(bool abIntimidate);
    bool GetBribedbyPlayer();
    void SetBribedbyPlayer(bool abBribe);
    bool GetForceUpdateQuestTarget() const { return GetBit(BOOL_FORCE_UPDATE_QUEST_TARGET); }
    void SetForceUpdateQuestTarget(bool abFlags) { SetBit(abFlags, BOOL_FORCE_UPDATE_QUEST_TARGET); }
    bool GetWasInFrustum() const { return GetBit(BOOL_WAS_IN_FRUSTUM); }
    void SetWasInFrustum(bool abFlags) { SetBit(abFlags, BOOL_WAS_IN_FRUSTUM); }
    bool GetShouldRotateToTrack() const { return GetBit(BOOL_SHOULD_ROTATE_TO_TRACK); }
    void SetShouldRotateToTrack(bool abFlags) { SetBit(abFlags, BOOL_SHOULD_ROTATE_TO_TRACK); }
    bool GetSoundCallbackSuccess() const { return GetBit(BOOL_SOUND_CALLBACK_SUCCESS); }
    void SetSoundCallbackSuccess(bool abFlags) { SetBit(abFlags, BOOL_SOUND_CALLBACK_SUCCESS); }
    bool GetOnDeath() const { return GetBit(BOOL_SET_ON_DEATH); }
    void SetOnDeath(bool abFlags) { SetBit(abFlags, BOOL_SET_ON_DEATH); }
    bool GetFootIKInRange() const;
    void SetFootIKInRange(bool);
    void SetEquippedWeight(float afvalue) { fEquippedWeight = afvalue; }

    float GetEquippedWeight() {
        if (IsOnMount())
            return 0.0f;
        if (fEquippedWeight < 0.0f)
            return CalcEquippedWeight();
        return fEquippedWeight;
    }

    void Jump(const float afRequestedJumpHeightC);
#ifdef BETAVERSION
    void ForceMovementDirection(const NiPoint3 &arDirectionEuler);
    void ForceMovementSpeed(float afSpeedMult);
    void ForceMovementRotationSpeed(const NiPoint3 &arRotationSpeedMult);
    void ForceMovementDirectionRamp(const NiPoint3 &arDirectionEuler, float afTime);
    void ForceMovementSpeedRamp(float afSpeedMult, float afTime);
    void ForceMovementRotationSpeedRamp(const NiPoint3 &arRotationSpeedMult, float afTime);
    void ForceTargetDirection(const NiPoint3 &arDirectionEuler);
    void ForceTargetSpeed(float afSpeedMult);
    void ForceTargetAngle(const NiPoint3 &arAngle);
    void ClearForcedMovement();
#endif
    bhkCharacterController * GetCharController() const;
    void EnableCollision() const;
    void DisableCollision() const;
    void StartFloating() const;
    void StopFloating() const;
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> & arRagdollPen) const;
    unsigned int CheckHighDetail();
    float GetLastTimeProcessed(bool aNegateTimeAdjustments);
    float GetLastDateProcessed();
    int GetLastDayProcessed();
    int GetLastMonthProcessed();
    int GetLastYearProcessed();
    void InitLastTimeProcessed();
    virtual bool IsTalking() const;
    virtual void Disable();
    PROCESS_TYPE GetCurrentProcessType() const;
    AIProcess * GetCurrentAIProcess() const { return pCurrentProcess; }
    void SetCurrentAIProcess(AIProcess * appross) { pCurrentProcess = appross; }
    void SetAlert(bool abflag);
    bool GetAlert();
    bool GetAlertSearch();
    bool GetSearchingInCombat() const { return GetBit(BOOL_SEARCHING_IN_COMBAT); }
    void SetSearchingInCombat(bool abSearchFlag) { SetBit(abSearchFlag, BOOL_SEARCHING_IN_COMBAT); }
    void SetCurrentCombatTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget) { hCurrentCombatTarget = ahTarget; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCurrentCombatTarget() const { return hCurrentCombatTarget; }
    void UpdateCombatData();
    void StopAlarmOnActor();
    bool GetGhost() const;
    void SetGhost(bool abflag);
    bool CanSkipActorUpdate();
    void ClearMoveModeAll();
    bool CanDrawWeapon() const;
    void UpdateWeaponState();
    SEX GetSex() const;
    SEX GetAnimationSex() const;
    bool IsAutoCalc();
    virtual void TryMoveToMiddleLow();
    bool OutsideSkyCellRange() const;
    virtual bool TryChangeSkyCellActorsProcessLevel();
    bool UpdateSkyCellSkin();
    void RemoveFarSkinObject();
    virtual void DoMoveToHigh();
    virtual void SaveGameTest();
    bool ShouldActorReset(unsigned int auiCurrentTime, bool abAllowHigh);
    virtual void TryUpdateActorLastSeenTime();
    void TryResetFadeDisable();
    void HandleActorReset(bool abForce);
    void HandleCorpseClear();
    void HideDroppedItems();
    unsigned int QLastSeenTime() const { return iLastSeenTime; }
    const char * GetClassFullName();
    const char * GetRaceFullName();
    virtual bool GetEditorLocation(NiPoint3 & arOriginalLocation, NiPoint3 & arOriginalAngle, TESForm *& arpLocationForm, TESForm * apLocationForm);
    virtual BGSLocation * GetEditorLocation() const { return pEditorLocation; }
    virtual void ForceEditorLocation(BGSLocation * apLocation);
    TESWorldSpace * GetEditorLocationWorld();
    TESObjectCELL * GetEditorLocationInteriorCell();
    NiPoint3 GetEditorLocationCoord() { return EditorLocCoord; }
    void SetEditorLocation();
    void SetEditorLocationForm(TESForm * apSpace);
    bool HasEditorLocation();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QMyKiller() const { return hMyKiller; }
    void SetMyKiller(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahKiller) { hMyKiller = ahKiller; }
    bool GetIgnoreCrime(PackageNS::CRIME_TYPE aeType, Actor * apCriminal, TESObjectREFR * apTarget, unsigned int aiCrimeGold);
    bool DetachCharController();
    bool RemoveCharController();
    virtual void SetParentCell(TESObjectCELL * apCell);
    virtual bool DetachHavok(NiAVObject * ap3d);
    virtual void InitHavok();
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3 & arVelocity) const;
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL & arCell) const;
    bool IsInPlayerFollowerWarpRestrictedArea() const;
    void WarpTo(const NiPoint3 & arPos, float fHeading, float fPitch, TESObjectCELL * apInterior, TESWorldSpace * apWorld, bool abUpdateData, bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
    void ForceUpdateCCPitchAndRollUsingNavmesh();
    virtual void Update3DPosition(bool abWarp);
    void Kill(Actor * apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
    bool GetKillQueued() const;
    void SetKillQueued(bool abValue);
    bool GetRagdollInstant() const;
    void SetRagdollInstant(bool abValue);
    bool GetAttackOnTheft() const { return GetBit(BOOL_ATTACK_ON_NEXT_THEFT); }
    void SetAttackOnTheft(bool abFlag) { SetBit(abFlag, BOOL_ATTACK_ON_NEXT_THEFT); }
    void DropAddOnObjects();
    virtual void ResetInventory(bool abLeveledOnly);
    bool RecalcLeveledActor(unsigned int auiCurrentTime);
    void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
    bool CanInteractionTeleport();
    bool InitializeChairBedQuickAnim(TESObjectREFR & arFurniture, unsigned int auiIndex, bool abQueueQuickPosition);
    QUICK_FURN_INIT InitializeChairBedQuickPosition();
    bool IsInSittingSleepingState(bool abIncludeMount);
    bool ReserveFurniture(TESObjectREFR * apFurniture);
    void ClearFurniture();
    void ClearFurnitureReservation();
    bool EnterFurniture();
    void StartFurnitureScaleAnim(float afNewScale);
    unsigned short GetLevel() const;
    unsigned short GetActorLevel() { return static_cast<TESNPC *>(GetObjectReference())->GetLevel(); }
    void SetSpellPoints(int);
    void ModSpellPoints(int);
    bool DoDamage(float afHealthDamage, Actor * apSource);
    void TakeRagdollFallDamage();
    float GetActorValuePercentage(const ActorValueInfo & arInfo, float afValue) const;
    float GetActorValuePercentage(const ActorValueInfo & arInfo) const;
    float GetStaminaPercentage();
    float GetHealthPercentage(float afValue) const;
    float GetHealthPercentage() const;
    bool IsActorValueDamaged(const ActorValueInfo & arInfo) const;
    void RestoreHealth(float afSecondsElapsed);
    void RestoreCondition(float afSecondsElapsed);
    void RestoreStamina(float afSecondsElapsed);
    void RestoreActionPoints(float afSecondsElapsed);
    void RestoreRads(float afSecondsElapsed);
    void RestoreFullHealthAndConditions();
    void SetVoiceTimer(float afTime) { fVoiceTimer = afTime; }
    float QVoiceTimer() { return fVoiceTimer; }
    float GetPercentVoiceDone();
    float QVoiceLengthTotal() { return fVoiceLengthTotal; }
    bool ShouldRestoreActorValue(CachedValues::Flags aeWhichFlag);
    void HandleRestoreActorValue(const ActorValueInfo & arInfo, float afSecondsElapsed);
    float GetRestoreActorValueRate(const ActorValueInfo & arInfo);
    bool UpdateRegenDelay(const ActorValueInfo & arInfo, float afSecondsElapsed);
    int GetActorBaseAggression();
    int GetActorBaseConfidence();
    int GetActorBaseEnergyLevel();
    int GetActorBaseMorality();
    int GetActorBaseMood();
    float GetSpeedMult() const;
    float GetAnimationMult() const;
    ACTOR_INTELLIGENCE_LEVEL GetIntelligenceLevel() const;
    void Process(float afDelta);
    void UpdateMovement(float afTimeDelta);
    void UpdateLowMovement(float afTimeDelta);
    void CheckForCellChange();
    void HandleSkyCellLoadedAreaChange();
    void ProcessMovementControllerMessages();
    void UpdateMovement_Primary(float afTimeDelta);
    void UpdateMovement_ResetBumpTimer();
    bool IsGraphDriven() const;
    bool IsGraphSetGraphDriven() const;
    bool GetTransformFromGraph() const;
    bool IsPlayingPathingInterruptibleIdle() const;
    bool SettleActorAtLocation();
    virtual void UpdateAnimation(float afDelta);
    bool ShouldSaveAnimationData() const;
    bool IsAnimationUpdating() const { return GetFlag(BOOL_SHOULD_ANIMGRAPH_UPDATE); }
    void UpdateAnimationMovement(float afDelta);
    void ClearAnimationStates();
    void ClearAttackStates();
    bool StartGreetingPlayer(TESTopicInfo * apTopicInfo, bool abActivated);
    void ResetGreetingTimer();
    void SayCrimeDialogue(PackageNS::CRIME_TYPE aeType, Actor * apCriminal, TESObjectREFR * apTarget, DIALOGUE_SUBTYPE eSubType);
    bool CheckRelationshipValueforCrime(unsigned int aiCrimegold, TESObjectREFR * apTarget);
    bool UpdateQueuedScenegraph();
    void ClearFromEquippedItems(TESForm * apForm);
    void HandleDefaultAnimationsSwitch();
    void HandleItemEquip(bool aAllowCulling);
    void ReparentWeapon(const TESObjectWEAP * apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
    TESFaction * GetCrimeTrackingFaction() const;
    void SetCrimeTrackingFaction(TESFaction * apFaction);
    bool CalculateSellsBuysObject(TESBoundObject * apObject, bool abBuying, bool abStolen, bool abBypassStolenCheck, bool abBypassKeywordCheck);
    void CalculateCurrentVendorFaction();
    TESObjectREFR * FindClosestLandingZone(const NiPoint3 & arLocation, bool abLand, bool abCrash);
    void FindClosestLandingZones(const NiPoint3 & arLocation, TESObjectREFR *& arpClosestLandMarker, TESObjectREFR *& arpClosestCrashMarker);
    TESObjectREFR * FindClosestPerch(const NiPoint3 & arLocation);
    bool GetAnimationMoveDelta(NiPoint3 & aMoveDelta);
    static BSEventNotifyControl MediatorCallback(const BSAnimationGraphEvent & arEventC, BSTEventSource<BSAnimationGraphEvent> * apSource);
    int GetCurrentPackageProcedure();
    const NiPoint3 GetCurrentPackageCoordinate();
    bool IsCurrentPackage(TESPackage * apPack);
    const char * GetCurrentPackageType();
    PackageLocation * GetCurrentPackageLocation();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR * apRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPackageTarget();
    TESPackage * GetCurrentEditorPackage();
    virtual TESPackage * CheckForCurrentAliasPackage();
    TESPackage * GetPackageSetAsPcurrent();
    void UnlockLockDoorsProcedure();
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void EvaluatePackageAfter3DLoaded(bool abResetAI);
    void InitiateDoNothingPackage();
    void InitiateUseWeaponPackage(TESBoundObject * apWeap, TESObjectREFR * apLocRef, TESObjectREFR * apTargRef, int aiAttackTimes, TESObjectREFR * apTargetLocRef, bool abCrouch, bool abHoldFire, bool abAlwaysHit, bool abDoNoDamage);
    void InitiateSummonCreatureDefendPackage(Actor * apActor);
    void InitiateAggroRadiusGuardPackage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActorToWarn);
    void InitiateImmediateWarningGuardPackage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActorToWarn, const IAIWorldLocation * apWarnAndAttackLocation, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOptionalTargetRef, PackageTarget * apSuspiciousOf, const IAIWorldLocation * apWarnFromLocation, const IAIWorldLocation * apWarnOnlyLocation, const IAIWorldLocation * apImmediateAttackLocation);
    void InitiateExplosionReactionPackage(TESObjectREFR *, Actor *);
    void InitiateGrenadeMineReactionPackage(TESObjectREFR *, Actor *, bool);
    void InitiateSurfacePackage();
    bool InitiateAvoidPackage(TESObjectREFR * apAvoidRef, float afTimer);
    void InitiateBumpReactionPackage(TESObjectREFR * apRef, bool abBigBump, bool abWorkBench);
    void InitiateMovementBlockedPackage();
    void ClearMovementBlockedPackage();
    void InitiateLandingPackage(TESObjectREFR * apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest, bool abUseFlightHeightOffset, const bool abProceduralCrashLandC);
    void InitiateLandingPackageAtLocation(const PackageLocation * apPackLoc, bool abAllowSearch, bool abAllowSearchNearDest, bool abUseFlightHeightOffset);
    void InitiateWaitForDialoguePackage();
    void InitiateWarnToLeavePackage(Actor * apActorToPursue, const IPackageDataAIWorldLocationHandle * apWhileWithinLoc);
    void InitiateKeepAnEyeOnPackage(Actor * apActorToPursue, const IPackageDataAIWorldLocationHandle * apWhileWithinLoc, const IPackageDataAIWorldLocationHandle * apUntilWithinLoc);
    TESPackage * InitiateEscortFollowerPackage(Actor & arLeader, const IPackageDataAIWorldLocationHandle * apDestination, TESPackage * apLeaderPack, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader);
    void InitiateDeadReaction(Actor * apTarget);
    void InitiateFavorPackage(TESObjectREFR * apRef, COMMAND_TYPE aeType);
    void InitiateCommandModeTravelPackage(TESObjectREFR * apRef, COMMAND_TYPE aeType);
    void InitiateCommandModeActivatePackage(TESObjectREFR * apRef, COMMAND_TYPE aeType);
    void InitiateLeaveWorkstationPackage(TESObjectREFR * apWorkstation);
    bool IsinSpectator();
    bool IsAlarmed();
    void ClearProcessAcquireList();
    void StealAlarm(TESObjectREFR * apRef, BGSObjectInstance * apObj, int ainumb, int aiTotal, TESForm * apowner, bool abAllowWarning);
    void PickpocketAlarm(TESObjectREFR * apRef, BGSObjectInstance * apObj, int ainumb);
    void AttackAlarm(Actor * apAttacker, bool abMinor);
    void MurderAlarm(TESObjectREFR * apRef);
    void TrespassAlarm(TESObjectREFR * apRef, TESForm * apOwnership, int aiCrime);
    bool IsPlayerResistingArrest();
    void SetPlayerResistingArrest(bool abChase, TESFaction * apFaction);
    bool IsArrestingActor();
    void CalculateShouldHelpArrestingGuard();
    void WarpActorAndFollowers(TESObjectREFR * apMarker, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible, bool abUpdateData);
    void WarpActorAndFollowers(const NiPoint3 & aLocation, float afAngle, float afPitch, TESObjectCELL * apCell, TESWorldSpace * apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible, bool abUpdateData);
    void WarpFollowers(const NiPoint3 & aLocation, float afAngle, float afPitch, TESObjectCELL * apCell, TESWorldSpace * apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible);
    bool CollectFollowers(BSScrapArray<Actor *> & arOutFollowers);
    float ComputeOffsetForFollowers(const BSScrapArray<Actor *> & arFollowers, float afDistanceBetweenFollowers);
    float ComputeOffsetForFollowers();
    bool AdjustTeleportLocationForFollowers(TESObjectCELL * apCell, TESWorldSpace * apWorld, float afHeading, NiPoint3 & arInOutLocation);
    float GetRadius() const;
    float GetPathingRadius() const;
    float GetFlightRadius() const;
    float GetWidth() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    float GetLength() const;
    float GetForwardLength() const;
    float GetHeight() const;
    float GetFloatHeight() const;
    float GetSneakHeight(bool abEyeLevel) const;
    float GetCurrentHeight() const;
    float GetStanceHeight(const ActorStance & arStance) const;
    void GetStanceHeights(BSTSmallArray<float, 6> & arHeightArray) const;
    float GetStanceEyeLevel(const ActorStance & arStance) const;
    float GetStanceLookingHeight(const ActorStance & arStance) const;
    bool CanSneak() const;
    bool IsFloating() const { return GetFloatHeight() > 0.0f; }
    bool IsPointSubmergedMoreThan(const NiPoint3 & aPoint, TESObjectCELL * apCell, float afHeight) const;
    float IsPointDeepUnderWater(const NiPoint3 & arPoint, TESObjectCELL * apCell, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > * aphOutWaterHandle) const;
    float GetTurningSpeed() const;
    float GetMoveModeSpeed() const;
    float GetPathGoalSpeed() const;
    float GetMaxCarryWeight();
    bool IsOverEncumbered() const;
    bool IsDraggingSomethingHeavy() const;
    float GetNormalizedSpeedFromMoveMode(bool abForceFast, bool abForceSlow) const;
    float GetNormalizedAcceleration() const;
    float GetNormalizedDeceleration() const;
    float GetNormalizedAngleAcceleration() const;
    void CalculateMountPointClear();
    bool IsMountPointClear() const { return GetFlag(BOOL_IS_MOUNT_POINT_CLEAR); }
    void SetMountPointClear(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_MURDER_ALARM;
        else
            uiFlags &= ~BOOL_MURDER_ALARM;
    }
    bool IsMountDismount() const { return GetFlag(BOOL_IS_GETTING_ONOFF_MOUNT); }
    void SetMountDismount(bool abFlag);
    bool IsInRandomScene() const { return GetFlag(BOOL_IN_RANDOM_SCENE); }
    void SetInRandomScene(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_HEADING_FIXED;
        else
            uiFlags &= ~BOOL_HEADING_FIXED;
    }
    void SetShouldAnimGraphUpdate(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_VOICE_FILE_DONE;
        else
            uiFlags &= ~BOOL_VOICE_FILE_DONE;
    }
    void SetShouldForceOneAnimGraphUpdate(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_RESET_AI;
        else
            uiFlags &= ~BOOL_RESET_AI;
    }
    void SetShouldForceAnimGraphUpdate(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_USE_EMOTION;
        else
            uiFlags &= ~BOOL_USE_EMOTION;
    }
    bool GetAngryAtPlayer() const { return GetFlag(BOOL_ANGRY_WITH_PLAYER); }
    void SetAngryAtPlayer(bool abFlag);
    bool QCanSpeak() const { return GetFlag(BOOL_CAN_SPEAK); }
    void SetCanSpeak(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_FORCE_UPDATE_QUEST_TARGET;
        else
            uiFlags &= ~BOOL_FORCE_UPDATE_QUEST_TARGET;
    }
    bool QMovementBlocked() const { return GetFlag(BOOL_MOVEMENT_BLOCKED); }
    void SetMovementBlocked(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_GIVE_PLAYER_XP;
        else
            uiFlags &= ~BOOL_GIVE_PLAYER_XP;
    }
    bool QUnderWater() const { return GetFlag(BOOL_UNDERWATER); }
    void SetUnderWater(bool abFlag) {
        if (abFlag)
            uiFlags |= 0x80000000;
        else
            uiFlags &= ~0x80000000;
    }
    bool QDoNotPadDuration() const;
    void SetDoNotPadDuration(bool abFlag) { SetBit(abFlag, BOOL_DONOTPADVOICE); }
    bool QShouldForceOneAnimGraphUpdate() { return GetFlag(BOOL_FORCE_ONE_ANIMGRAPH_UPDATE); }
    bool QSayingPlayerHello() const { return GetFlag2(BOOL_SAYING_HELLO); }
    void SetSayingPlayerHello(bool abFlag) {
        if (abFlag)
            uiMoreFlags |= BOOL_DELAY_UPDATE_SCENEGRAPH;
        else
            uiMoreFlags &= ~BOOL_DELAY_UPDATE_SCENEGRAPH;
    }
    bool QRunEndResult() const { return GetFlag2(BOOL_END_RESULT_RUN); }
    void SetRunEndResult(bool abFlag) {
        if (abFlag)
            uiMoreFlags |= BOOL_PROCESS_ME;
        else
            uiMoreFlags &= ~BOOL_PROCESS_ME;
    }
    void SetStartSceneInfoRun(bool abFlag) {
        if (abFlag)
            uiMoreFlags |= BOOL_IGNORE_CHANGE_ANIMATION_CALL;
        else
            uiMoreFlags &= ~BOOL_IGNORE_CHANGE_ANIMATION_CALL;
    }
    bool QStartSceneInfoRun() const { return GetFlag2(BOOL_HAS_INFO_START_SCENE_RUN); }
    bool IsInDialoguewithPlayer() const { return GetFlag2(BOOL_IN_DIALOGUE_SCENE_PLAYER); }
    bool QHoldScenePackage() const { return GetFlag2(BOOL_HAS_HOLD_PACKAGE_SCENE); }
    void SetHoldScenePackage(bool abFlag) {
        if (abFlag)
            uiMoreFlags |= BOOL_HEADING_FIXED;
        else
            uiMoreFlags &= ~BOOL_HEADING_FIXED;
    }
    bool QFadingVoice() const { return GetFlag2(BOOL_FADING_VOICE); }
    void SetFadingVoice(bool abFlag) {
        if (abFlag)
            uiMoreFlags |= BOOL_SOUND_FILE_DONE;
        else
            uiMoreFlags &= ~BOOL_SOUND_FILE_DONE;
    }
    bool QAllowInstantFurniturePopinPlayerCell() const { return GetFlag(BOOL_ALLOW_INSTANT_FURNITURE_POP_IN_PLAYER_CELL); }
    void SetAllowInstantFurniturePopinPlayerCell(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_SOUND_CALLBACK_SUCCESS;
        else
            uiFlags &= ~BOOL_SOUND_CALLBACK_SUCCESS;
    }
    void SetIncAnimBoneUpdateMin(bool abFlags) {
        if (abFlags)
            uiFlags |= BOOL_SET_ON_DEATH;
        else
            uiFlags &= ~BOOL_SET_ON_DEATH;
    }
    bool CanEssentialDownSpeak() const { return (uiFlags & 0x200) ? true : false; }
    void SetEssentialDownSpeak(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_IN_TEMP_CHANGE_LIST;
        else
            uiFlags &= ~BOOL_IN_TEMP_CHANGE_LIST;
    }
    bool GetHasBeenEaten();
    void SetHasBeenEaten(bool abFlag);
    virtual void CollectPickNodes();
    void UpdatePickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & GetBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped);
    virtual void SetObjectReference(TESBoundObject * apObject);
    TESRace * GetRace() const { return pRace; }
    TESClass * GetClass();
    bool ShouldTalkTo(TESObjectREFR * apRef);
    bool CanTalk();
    bool ShouldSteal(TESObjectREFR * apRef, TESBoundObject * apObj);
    bool ShouldExamine(TESObjectREFR * apRef);
    void InitPackageLocations(bool abUseInitialPackage, BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> * aspRequest);
    void InitPackageLocations(bool abUseInitialPackage);
    void FinalizeInitPackageLocationsFromPathing(const NiPoint3 & arLoc, float aHeading, TESObjectCELL * apIntCell, TESWorldSpace * apWorld);
    void EndInterruptPackage(bool bNotRunOnceDialogue);
    TESCombatStyle * GetCombatStyle() const;
    bool PathFindImmediate();
    void SetCombatStyle(TESCombatStyle * apCombatStyle);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    float GetEyeLevel() const;
    float GetReach() const;
    float GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon) const;
    bool IsMobile() const;
    bool CanMove() const;
    bool CanRotate();
    virtual bool IsDead(bool abNotEssential) const;
    bool IsDying() const { return GetLifeState() == ACTOR_LIFE_STATE_DYING; }
    bool IsKnockedOut() const;
    bool IsKnockedDown() const;
    bool CanKnockDown(bool abAllowDeadActors);
    bool IsAnimationDriven() const;
    bool IsMovementAnimationDriven() const;
    bool IsEssentialDown() const { return GetLifeState() == ACTOR_LIFE_STATE_ESSENTIAL_DOWN; }
    bool IsInBleedout() const { return GetLifeState() == ACTOR_LIFE_STATE_BLEEDOUT; }
    bool IsUnconscious() const { return GetLifeState() == ACTOR_LIFE_STATE_UNCONSCIOUS ? true : false; }
    void SetUnconscious(bool abFlag);
    bool IsRestrained() const { return GetLifeState() == ACTOR_LIFE_STATE_RESTRAINED ? true : false; }
    void SetRestrained(bool abFlag);
    bool IsReanimated() const { return GetLifeState() == ACTOR_LIFE_STATE_REANIMATE ? true : false; }
    void SetReanimated(bool abFlag);
    bool ShouldBeRagdolled() const;
    void Reset3D(bool abReloadAll, unsigned int auiAdditionalFlags, bool abQueueReset, unsigned int auiExcludeFlags);
    float GetClothingValue();
    virtual void SetActionComplete(bool abValue);
    void SetCommandState(bool abFlag, bool abWorkShopCommandMode);
    bool GetCommandState();
    bool GetCommandWorkshopState();
    bool WouldDoPlayerAFavor(TESObjectREFR * apRef);
    NiNode * GetDogNose();
    void DropDogItems();
    void QueueAttachDogObject(ENUM_FORM_ID aeType, NiAVObject * apObject, TESBoundObject * apBound);
    void DoCommand(TESObjectREFR * apRef);
    void UpdateCommandState();
    void ComputenewRangeDistance();
    bool CalculateBribeSuccess();
    unsigned int CalculateBribeAmount();
    bool CalculateIntimidateSuccess();
    bool ChangeProcessLevel(PROCESS_TYPE aeProcessLevel);
    bool ChangeProcessLevel(bool & abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    PROCESS_TYPE GetDesiredProcessLevel() const;
    bool ShouldAIProcessActor() { return !GetInTempChangeList() && !IsStillLoading() && GetProcessMe() && pCurrentProcess; }
    bool GetProcessMe() const { return GetBit(BOOL_PROCESS_ME); }
    void SetProcessMe(bool abFlags, bool abStopVoice);
    bool QVoicePausedByScript() const { return GetBit(BOOL_VOICE_PAUSED_BY_SCRIPT); }
    void GetMissedPacks(BSScrapArray<TESPackage *> & arMissedA) const;
    TESForm * GetAsForm();
    float DifficultyLevelAdjustHealthModifier(float afValue);
    bhkCharacterController * Move(float afDeltaTime, const NiPoint3 & arDeltaMove, bool abDefer);
    static void InventoryWeightModified(Actor * apActor, float afOriginalValue, float afNewValue);
    virtual void DoTrap(TrapData & arTrapData);
    virtual void DoTrap(TrapEntry * apTrap, TargetEntry * apTarget);
    void PutItemInReference(TESBoundObject *, TESObjectREFR *, int, unsigned int);
    TESBoundObject * GetObjectBeingEscorted(unsigned int * apuiRefID);
    TESBoundObject * GetBestFoodItem() const;
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
    virtual void ClearAll3DUpdateFlags();
    void EquipBestWeapon();
    void UnequipAll();
    void ReEquipAll();
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance & arObject, const BGSEquipSlot * apEquipSlot);
    virtual float AdjustItemWeight(TESBoundObject & arObject, const BGSInventoryItem::Stack & arStack, float afWeight, bool * apShouldModifyWholeStack_OUT);
    unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const;
    float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const;
    void SetCurrentAmmoCount(BGSEquipIndex aEquipIndex, unsigned int auiCount);
    void SyncAIProcessToInventory();
    bool CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, bool abInInventory) const;
    void ResetArmorRating();
    static void RemovePickedUpObjectFromWorld(TESObjectREFR * apPickedUpRef, bool abDelete);
    bool CanBeDisarmed() const;
    bool Disarm(Actor * apAttacker);
    virtual void AddObjecttoContainer(TESBoundObject * apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR * apOldContainer, ITEM_REMOVE_REASON aReason);
    void AdjustArrowsInQuiver(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped, BGSEquipIndex aEquipIndex, NiNode * apQuiverBone);
    void InterruptAttack();
    bool HasObjects(TESBoundObject * apObj, PACKAGE_OBJECT_TYPE aeFormID, int ainumber, unsigned int aId, PACKAGE_OBJECT_TYPE & aeMatchId) const;
    bool AddSpell(SpellItem * apSpellIn);
    bool RemoveSpell(SpellItem * apSpellIn);
    bool ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    bool EquipAmmo(BGSEquipIndex aEquipIndex);
    void AlertAccompanyToPackageChange();
    bool IsInCombatantFaction() const;
    bool AreCombatTargetsInCombatantFaction() const;
    Actor * IsInCombatWithGuard();
    ACTOR_COMBAT_STATE GetCombatState() const;
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
    void CombatStateActiveChange(bool abActive);
    float GetDamagePerSecond(Actor * apTarget);
    float CalculateDamagePerSecond(Actor * apTarget);
    void ResetDamagePerSecond(Actor * apTarget);
    float CalculateCombatStrength(Actor * apTarget);
    bool CanAttackActor(Actor * apActor);
    bool GetShouldAttackActor(Actor * apActor, char acAttacked);
    bool ShouldAttackWithoutCrime(Actor * apActor);
    bool GetShouldHelp(Actor * apActor);
    bool GetHostileToActor(Actor * apActor);
    bool ShouldAttackKillActor(Actor * apTarget);
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject *, BSScrapArray<BSStaticStringT<260> > &) const;
    bool IsVisible(unsigned int auiVisMask) const { return (nVisFlags & auiVisMask) == auiVisMask; }
    void SetVisibilityMask(bool, unsigned int);
    void SetVisibilityFlags(unsigned int auiVisFlags) { nVisFlags = auiVisFlags; }
    bool InitiateTresPassPackage(TrespassPackage * apPack);
    virtual bool UpdateInDialogue(DialogueResponse *, bool);
    float SpeakSoundFunction(const char * apSoundFile, BSSoundHandle & aSoundHand, BGSKeyword * apArchTypeAnimation, int aiStringLength, bool abSetEmotion, BGSSoundOutput * apOutputModel, bool abQueue, bool abLip, bool abPCapcall);
    void VoiceSoundFunctionEx(BSSoundHandle & arOutHandle, TESTopic * apTopic, Actor * apTarget, BGSSoundOutput * apOutputModel, bool abNeverSubtitle, bool abForceCorrectDuration, bool abSayTo);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    void LoadLipFile(const char * apSoundFile, bool abQue);
    void PlayListenIdle(TESIdleForm * apResponseListenerIdle);
    bool PlayTalkIdle(TESIdleForm * apResponseSpeakerIdle, const char * arSoundFile);
    void HeavyBreath(DIALOGUE_SUBTYPE aeSubType, bool abInterrupt);
    bool GetShouldUseEmotionAnimation() const;
    void SetShouldUseEmotionAnimation(bool abFlag) { SetBit(abFlag, BOOL_USE_EMOTION); }
    void SetChaseBip(bool abTF);
    void InitiateAlarm(Crime * apCrime, int aiProcedureIndex, bool abSendAlarm, Actor * apActor);
    void InitiateSpectator(Actor * apCombatant);
    void InitiateNewFlee(TESObjectREFR * apFleeFromRef, float afFleeDist, float afGoalRadius, float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget);
    void InitiateStealWarning(TESForm * apOwner);
    void InitiatePickPocketWarning(Actor * apActor);
    bool IsProcessingTresPassAlarm();
    bool CanBeActivated() const;
    CFilter GetCollisionFilter() const;
    CFilter GetCollisionObjectFilter();
    unsigned int GetCurrentCollisionGroup() const;
    void CleanUpOtherMobileObjects();
    void DeleteCurrentProcess();
    virtual void SetDelete(bool abDeleted);
    virtual BGSAnimationSequencer * GetSequencer() const;
    bool IsAngryWithPlayer();
    bool CalculateDarkEnoughForTorch();
    void InitiateFindWeaponorArrow(bool baArrow, int aiNumber);
    int GetDispositionForEmotions();
    bool CalculateOffersServices();
    bool GetOfferBarter();
    float GetAlphaMult();
    void SetAlphaMult(float afAlpha);
    void FadeIn();
    void FadeOut();
    float GetFadePercent();
    bool StartCombat(Actor * apTarget, Actor * apAlly);
    CombatController * QCombatController() const { return pCombatController; }
    void SetCombatController(CombatController * apCombatController) { pCombatController = apCombatController; }
    bool IsInActiveCombat() const;
    bool IsIgnoringCombat() const;
    void HandleCombatProcessLevelChange(PROCESS_TYPE aeOldLevel, PROCESS_TYPE aeNewLevel);
    float GetArmorRating() const;
    float CalcArmorRating(const BGSInventoryItem & arItem, unsigned int auiStackID) const;
    float CalcArmorRating();
    float GetArmorBaseFactorSum();
    static float GetBaseDamageResistance(const ActorValueOwner * apActor, const ActorValueInfo & arInfo);
    const NiPointer<BGSAttackDataMap> & GetAttackDataMap() const;
    bool IsInCombatWithActor(Actor * apActor) const;
    bool IsFleeing();
    bool IsTrespassing() { return GetFlag(BOOL_TRESPASSING); }
    void SetTrespassing();
    bool IsFollowing(Actor * apLeader);
    bool IsFollowing();
    bool IsEscorterBehind();
    bool IsSameProcessLevel(Actor * apActor);
    bool IsRefractive();
    BGSObjectInstance GetEquippedItem(BGSEquipIndex aEquipIndex) const;

    // The item at an equip index if its form is of the given type.
    template <class T, int iFormType>
    BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const {
        BGSObjectInstance equippedObj = GetEquippedItem(aEquipIndex);
        return equippedObj.QObject() && equippedObj.QObject()->GetFormType() == iFormType ? BGSObjectInstanceT<T>(equippedObj)
                                                                                          : BGSObjectInstanceT<T>(0, 0);
    }

    const NiPoint3 GetWeaponPosition(BGSEquipIndex aEquipIndex);
    bool GetWeaponMovement(BGSEquipIndex aEquipIndex, NiPoint3 & arDirection);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentMeleeAttackWeapon() const;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) const;
    BGSEquipIndex GetRangedWeaponEquipIndex() const;
    BGSEquipIndex GetCurrentMeleeAttackEquipIndex() const;
    BGSEquipIndex GetAttackEquipIndex(ATTACK_STATE_ENUM aeAttackState) const;
    void SetCurrentWeaponEnchantment(EnchantmentItem * apEnchantment, BGSEquipIndex aEquipIndex);
    EnchantmentItem * GetCurrentWeaponEnchantment(BGSEquipIndex aEquipIndex) const;
    AlchemyItem * GetCurrentWeaponPoison(BGSEquipIndex aEquipIndex) const;
    float GetCurrentWeaponHealthPct(BGSEquipIndex aEquipIndex) const;
    TESObjectLIGH * GetCurrentTorch(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectARMO> GetCurrentShield() const;
    void HideShield(bool abHide);
    void HideShieldHelper(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> aspBiped, bool abHide);
    NiAVObject * GetFireNode(BGSEquipIndex aEquipIndex) const;
    const NiPointer<BGSAttackData> & GetCurrentAttackData() const;
    SubgraphIdentifier GetCurrentEquipmentSet() const;
    bool GetCurrentEquipmentArray(BSScrapArray<const IKeywordFormBase *> & arEquipmentArray) const;
    bool GetAttackArray(BSScrapArray<InteractionUtils::InteractionCombatData> & arAttackAnimationArray) const;
    float GetRunSpeed() const;
    float GetWalkSpeed() const;
    float GetFlyWalkSpeed() const;
    float GetFlyRunSpeed() const;
    void AdjustSpeedForFollowing(Actor & arLeader, float & fspeed, float afMinRadius, float afMaxRadius, float afDistToTarget);
    int ModifyMoveModeForFollow(Actor & arLeader, int emovemode, float afbaseRadius, float afDistToTargetSq);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    float GetLooking() const;
    void SetLooking(float afAngle);
    void ModLooking(float afModAngle);
    float GetBanking() const;
    void SetBanking(float afAngle);
    void ModBanking(const float afModAngleC);
    void ClearDeathState();
    void SetEssentialDown(bool abValue);
    ACTOR_CRITICAL_STAGE GetCriticalStage() { return eCriticalStage; }
    void SetCriticalStage(ACTOR_CRITICAL_STAGE aeStage);
    void ApplyCriticalStage();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHeadingTarget();
    bool DetectMalformedPath(NiPoint3 & arFirstValidNodePos);
    bool MoveToSafePoint(bool abForceMove);
    void RemoveFleeTarget(TESObjectREFR * apRef);
    bool IsContinuingPackageforPC();
    void SetIsContinuingPackage(bool abflag);
    void RemoveMiddleHighExtra();
    bool MovetoHigh();
    bool MovetoLow(bool bTempChangeListadd);
    bool MovetoMiddleLow();
    bool MovetoMiddleHigh();
    bool IsCloseToGround(float afHeight);
    bool IsRunningRunOnce();
    bool GetShowHealthBar();
    bool GetInWater() const { return GetBit(BOOL_IN_WATER); }
    void SetInWater(bool abFlags) { SetBit(abFlags, BOOL_IN_WATER); }
    void SetFaceGenGeomHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > & arhHandle);
    static bool ProcessInWater(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float);
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f &, const hkVector4f &);
    void FindASpellToUse(PACKAGE_OBJECT_TYPE aeSpellType, bool abDualCast, MagicSystem::CannotCastReason * apReason);
    NiPoint3 GetCoverPoint(float, NiPoint3);
    NiNode * GetClosestBone(NiPoint3 & arImpactLocation, const NiPoint3 & arMovementDirection);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode * apNode);
    bool IsSkinnedToLimb(NiAVObject * apSkin, unsigned char acSegmentIndex);
    bool IsSkinnedToDismemberedLimb(unsigned char acSegmentIndex);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject * apOldLimb, const NiTransform & aTrans);
    void SpawnExplosionSpecialDebris3D(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject * apOldLimb, NiPointer<NiNode> & arOutNodePtr);
    void RestoreDismembermentData();
    void DismemberLimbs(const HitData & arData, const BGSObjectInstance & arDeathObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, bool abForceBloodyMess, bool abForceDismember, bool abForceExplode);
    void HideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiNode * apDismemberedLimbRoot, NiNode * apReplacementLimb, bool abExplosion);
    void HideDecapitateParts(NiAVObject *, bool, bool);
    void ProcessNonLethalDismemberment(BGSBodyPart * apBodyPart);
    void UpdateDismemberedLimbVel();
    void ClearDismemberedLimbs();
    void CreateDismemberedLimbs();
    bool RemoveDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRetarget);
    bool RestoreDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void SetupDismembermentGoreTransform(const BGSBodyPart & arBodyPart, const NiAVObject & arGoreObject, float afCutXOffset, NiTransform & arTransform);
    void WaitforPlayerAtJailMarker(TESObjectREFR * apPrisonMarker, bool abSetWaiting);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int * apCRCA, unsigned int auiRequestSize) const;
    bool GetMurderAlarm() const { return GetBit(BOOL_MURDER_ALARM); }
    void SetMurderAlarm(bool abFlags) { SetBit(abFlags, BOOL_MURDER_ALARM); }
    void ClearProcessItems();
    virtual BSFaceGenNiNode * GetFaceNodeSkinned();
    void StoreHeadNodes(NiAVObject * apRoot, BSFaceGenNiNode * apOutNodeSkinned);
    void OnArchetypeChanged(const BSFixedString & arNewArchetype);
    void TriggerPain(bool abVoice, bool abBlur);
    void CheckInCombat();
    bool IsLocationSafe(NiPoint3 & aLocation);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
    void SetCommandedActor(bool abCommanded) {
        if (abCommanded)
            uiFlags |= BOOL_EVP_BUFFERED;
        else
            uiFlags &= ~BOOL_EVP_BUFFERED;
    }
    bool IsCommandedActor() const { return GetFlag(BOOL_IS_COMMANDED_ACTOR); }
    int GetFactionReaction(Actor * apActor, int & airank, TESFaction *& apthisfaction, TESFaction *& aptargfaction);
    int GetFactionMinorCrime();
    int GetFactionMajorCrime();
    void AddFactionMinorCrime(int aiNum);
    void AddFactionMajorCrime(int aiNum);
    FIGHT_REACTION GetFactionFightReaction(TESFaction * apActor);
    FIGHT_REACTION GetFactionFightReaction(Actor * apActor);
    FIGHT_REACTION CalculateFactionFightReaction(Actor * apActor, bool abIgnoreCrimeFaction);
    void ClearCachedFactionFightReaction(Actor * abClearOtherActors);
    void ClearCachedFactionFightReaction(bool abClearOtherActors);
    void UpdateCachedFactionData();
    ACTOR_AGGRESSION GetActorAggression();
    ACTOR_ASSISTANCE GetActorAssistance();
    ACTOR_CONFIDENCE GetActorConfidence();
    void AddRemoveRelationsonOwnershipFactionsToPlayer(bool abAdd, unsigned int aeLevel);
    void RemoveEnemyFlagFromAllFactions();
    int GetFactionRank(const TESFaction * apFaction, bool abPC) const;
    void SetFactionRank(TESFaction * apFaction, char acRank);
    void ModFactionRank(TESFaction * apFaction, char acModify, bool abPC);
    void AddCrimeTrackingFactionCrimeGold(Crime * apCrime);
    unsigned short CalculateCrimeGold(PackageNS::CRIME_TYPE aeType, TESFaction * apCrimeFaction, unsigned int aiValue);
    void AddBackCrime(Crime * apCrime);
    bool HasFactionThatCaresAboutCrime(TESFaction * apFaction);
    TESNPC * GetNPC() const;
    bool IsUnique() const;
    bool ShouldQueueEquipObject(TESBoundObject * apObject) const;
    void QueueEquipObject(TESBoundObject * apObject, ObjectEquipParams & arParams);
    void QueueUnequipObject(TESBoundObject * apObject, ObjectEquipParams & arParams);
    virtual void SetEquipStateLocked(TESBoundObject * apObject, bool abLock);
    void AddFaction(TESFaction * apFaction, int aiRank);
    void RemoveFaction(TESFaction * apFaction);
    void AnticipateHit(Actor * apAttacker);
    void HitMe(const HitData & arData);
    bool IsRagdollAtRest();
    HitData * GetLastHitData();
    void SetLastHitData(const HitData & arData);
    void ClearLastHitData();
    void CreateBlood(float, const HitData &);
    void CreateBloodOnWeapon(float afDamage, const HitData & arHitData, Actor * apTarget);
    void ProcessDamageImpacts();
    void ForEachPerk(PerkRankVisitor & arVisitor);
    void AddPerk(BGSPerk * apPerk, unsigned char acRank);
    void RemovePerk(BGSPerk * apPerk);
    void AddTemporaryPerk(BGSPerk * apPerk);
    void RemoveTemporaryPerk(BGSPerk * apPerk);
    unsigned char GetPerkRank(const BGSPerk * apPerk);
    void AddPerkEntry(BGSPerkEntry * apPerkEntry);
    void RemovePerkEntry(BGSPerkEntry * apPerkEntry);
    void ResetCachedValuesForPerk();
    void ClearPerks();
    void DoRemovePerk(BGSPerk * apPerk, bool abTemporary);
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeAttackState);

    // The functor gets the state, the weapon and its equip index. Without a weapon in the hands the state is that of the actor itself.
    template <class Functor>
    BSContainer::ForEachResult ForEachAttackState(const Functor &arFunctor) const {
        bool bfoundMeleeAttackState = false;
        BSContainer::ForEachResult eresult =
            GetCurrentAIProcess()->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
                ATTACK_STATE_ENUM eattackState = arEquippedWeapon.QWeaponData().QAttackState();
                bfoundMeleeAttackState =
                    bfoundMeleeAttackState || (eattackState >= ATTACK_STATE_DRAW && eattackState <= ATTACK_STATE_BASH);
                return eattackState != ATTACK_STATE_NONE
                           ? arFunctor(eattackState, arEquippedWeapon.QWeapon(), arEquippedWeapon.QEquipIndex())
                           : BSContainer::Continue;
            });
        if (eresult == BSContainer::Continue && !bfoundMeleeAttackState && GetMeleeAttackState() != ATTACK_STATE_NONE)
            eresult = arFunctor(GetMeleeAttackState(), BGSObjectInstanceT<TESObjectWEAP>(0, 0), BGSEquipIndex::DEFAULT);
        return eresult;
    }

    bool IsAttacking(BGSEquipIndex aEquipIndex) const;
    bool IsMidAttack(BGSEquipIndex aEquipIndex) const;
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
    bool IsPowerAttacking() const;
    bool IsMeleeAttacking() const;
    bool IsStartingMeleeAttack() const;
    bool IsMidMeleeAttack() const;
    bool IsRangedAttacking(BGSEquipIndex aEquipIndex) const;
    bool IsMidRangedAttack(BGSEquipIndex aEquipIndex) const;
    bool IsBashing() const;
    bool IsBlindFiring() const;
    bool IsStartingAction();
    bool IsMidAction();
    bool CanMeleeAttack() const;
    bool CanRangedAttack(BGSEquipIndex aEquipIndex) const;
    bool CanThrow(BGSEquipIndex aEquipIndex) const;
    bool CanBash() const;
    bool CanParry() const;
    bool CanCast(MagicSystem::CastingSource aeSource) const;
    bool CanEquip() const;
    void StopAttack(BGSEquipIndex aEquipIndex);
    bool QAttackingDisabled() const { return GetFlag(BOOL_ATTACKING_DISABLED); }
    void SetAttackingDisabled(bool abValue) {
        if (abValue)
            uiFlags |= BOOL_VOICE_PAUSED_BY_SCRIPT;
        else
            uiFlags &= ~BOOL_VOICE_PAUSED_BY_SCRIPT;
    }
    bool QCastingDisabled() const { return GetFlag(BOOL_CASTING_DISABLED); }
    void SetCastingDisabled(bool abValue) {
        if (abValue)
            uiFlags |= BOOL_WAS_IN_FRUSTUM;
        else
            uiFlags &= ~BOOL_WAS_IN_FRUSTUM;
    }
    void BlockHit();
    void Recoil(bool abLargeRecoil);
    ANIM_GROUP_ENUM Dodge(unsigned char acMoveDir);
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction * apAction, const HitData * apHit);
    void SetBodyPartHitGraphVariable(const HitData * apHit);
    void SetHitDirection(TESObjectREFR * apSource);
    int GetActionSoundValue() { return iActionValue; }
    void SetActionSoundValue(int aiValue);
    void SetRunOnceExtraPackage(TESPackage * apPack, char acDay);
    void AddFollower(Actor * apFollower, float afIntendedDistance);
    bool HasFollower(Actor * apFollower);
    bool IsEscortingPlayer();
    void StartMeleeAttack(BGSEquipIndex aEquipIndex, const NiPointer<BGSAttackData> & arspAttackData);
    void AnticipateMeleeAttack(BGSEquipIndex aEquipIndex);
    void MeleeAttack(BGSEquipIndex aEquipIndex, bool abInCombatAttack);
    bool QIsPlayerOrTeammate() const { return QIsPlayer() || IsPlayerTeammate(); }
    bool IsPlayerTeammate() const { return GetBit(BOOL_PLAYER_TEAMMATE); }
    void SetPlayerTeammate(bool abValue, bool abCanDoFavor, bool abGivePlayerXP);
    void SetAttackOnSight(bool abAttack);
    bool QAttackOnSight() const { return GetFlag(BOOL_ATTACK_ON_SIGHT); }
    void SetEssential(bool abEssential);
    bool QEssential() const { return GetFlag(BOOL_ESSENTIAL); }
    void SetProtected(bool abProtected);
    bool QProtected() const { return GetFlag(BOOL_PROTECTED); }
    void SetSceneRotationHeadTrack(bool abSceneHeadTrackRotation);
    bool QSceneHeadTrackRotation() const { return GetFlag(BOOL_SCENE_HEADTRACK_ROTATION); }
    void SetCrimeSearch(bool abCrimeSearch);
    bool QCrimeSearch() const { return GetFlag(BOOL_CRIME_SEARCH); }
    void SetMovingIntoLoadedArea(bool abMoving);
    bool QMovingIntoLoadedArea() const { return GetFlag(BOOL_MOVING_INTO_LOADED_AREA); }
    void SetNotShowOnStealthMeter(bool abShow);
    bool QNotShowOnStealthMeter() const { return GetFlag(BOOL_DO_NOT_SHOW_0N_STEALTH_METER); }
    bool GetCanDoFavor(bool abWhileDown) const;
    void SetCanDoFavor(bool abCanDoFavor);
    bool QGivePlayerXP() const;
    void SetGivePlayerXP(bool);
    void SetDisableNoncombatHealRateBonus(bool abValue) {
        if (abValue)
            uiMoreFlags |= BOOL_VOICE_FILE_DONE;
        else
            uiMoreFlags &= ~BOOL_VOICE_FILE_DONE;
    }
    bool QDisableNoncombatHealRateBonus() const { return GetFlag2(BOOL_DISABLE_NONCOMBAT_HEALRATE_BONUS); }
    void SetOnlyRunScenePackage(bool abValue) {
        if (abValue)
            uiMoreFlags |= BOOL_IN_TEMP_CHANGE_LIST;
        else
            uiMoreFlags &= ~BOOL_IN_TEMP_CHANGE_LIST;
    }
    bool QOnlyRunScenePackage() { return GetFlag2(BOOL_ONLY_RUN_SCENE_PACKAGE); }
    void SetNoCommandSceneState(bool abValue) {
        if (abValue)
            uiMoreFlags |= BOOL_FORCE_UPDATE_QUEST_TARGET;
        else
            uiMoreFlags &= ~BOOL_FORCE_UPDATE_QUEST_TARGET;
    }
    bool QNoCommandSceneState() const { return GetFlag2(BOOL_NO_COMMAND_SCENE_STATE); }
    void SetEvalSceneStopCombat(bool abValue) {
        if (abValue)
            uiMoreFlags |= BOOL_SEARCHING_IN_COMBAT;
        else
            uiMoreFlags &= ~BOOL_SEARCHING_IN_COMBAT;
    }
    bool QEvalSceneStopCombat() const { return GetFlag2(BOOL_EVAL_SCENE_STOP_COMBAT); }
    void SetDisableQueued(bool abValue) {
        if (abValue)
            uiMoreFlags |= BOOL_DO_NOT_RUN_SAY_TO_CALLBACK;
        else
            uiMoreFlags &= ~BOOL_DO_NOT_RUN_SAY_TO_CALLBACK;
    }
    bool QDisableQueued() const { return GetFlag2(BOOL_DISABLE_QUEUED); }
    void SetOnWaterNavmesh(bool abValue) {
        if (abValue)
            uiMoreFlags |= BOOL_DEAD_FLAG;
        else
            uiMoreFlags &= ~BOOL_DEAD_FLAG;
    }
    bool QOnWaterNavmesh() const { return GetFlag2(BOOL_ON_WATER_NAVMESH); }
    void SetSkipInventoryReset(bool abValue) {
        if (abValue)
            uiMoreFlags |= BOOL_FORCE_GREETING_PLAYER;
        else
            uiMoreFlags &= ~BOOL_FORCE_GREETING_PLAYER;
    }
    bool QSkipInventoryReset() const { return GetFlag2(BOOL_SKIP_INVENTORY_RESET); }
    void UpdateGuardingBehavior();
    bool IsImmobile() const;
    bool IsOnCeiling() const;
    virtual bool IsChild() const;
    bool CanChildUseObject(TESObjectREFR * apObjectRef) const;
    virtual bool IsInvulnerable() const;
    float GetVATSAreaFree(TESObjectREFR * apTarget, float afAngle);
    float GetVATSTargetVisible(TESObjectREFR * apTarget, float afAngle);
    bool GetVATSTargetLimbVisible(TESObjectREFR * apTarget);
    bool GetLocationCleared() const;
    bool ShouldReset(unsigned int auiCurrentTime, bool abAllowHigh) const;
    void SetLastSeenTime(unsigned int auiForcedTime);
    void ForceLastSeenTime(unsigned int aiTime) { iLastSeenTime = aiTime; }
    bool IsTryingToEnterFurniture() const;
    void DoDeathStuff();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDialogueItemTarget() { return hDialogueItemTarget; }
    void SetDialogueItemTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahpref) { hDialogueItemTarget = ahpref; }
    bool IsInAir() const;
    void SetRotation(const NiPoint3 & arRot);
    TESPackage * GetCurrentPackage() const;
    bool IsinDialogue();
    unsigned int GetChangeFlagsForPackage(TESPackage * apPackage);
    virtual void StopCurrentDialogue(bool abForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    void AddChangeFlagsForPackage(TESPackage * apPackage);
    BSSoundHandle PlayASound(const BGSSoundDescriptorForm & arSound, bool abOneShot);
    BSSoundHandle PlaySoundByEditorName(const char * apEditorName, bool abLoop, unsigned int aiSoundType, bool abAllowCopy);
    static void SayToCallBack(void * apContext, bool abSucceeded);
    static void ChangeDialogueAnimation(void * apContext, bool abSucceeded);
    static void DialogueConversationCallBack(void * apContext, bool abSucceeded);
    static void SoundFileCallBack(void * apContext, bool abSucceeded);
    static void DisplaySubTitleCallback(void *, int);
    static void SoundFileStartedCallBack(void *, int);
    void SetSoundCallBack(char acCallBack) { cSoundCallBackSet = acCallBack; }
    void SetSoundCallBackSuccess(bool abSuccess) { SetBit(abSuccess, BOOL_SOUND_CALLBACK_SUCCESS); }
    char QSoundCallback() { return cSoundCallBackSet; }
    bool QSoundCallBackSuccess() const;
    bool GetIgnoreChangeAnimationCall() const;
    void SetIgnoreChangeAnimationCall(bool);
    bool GetSoundFileDone() const { return GetBit(BOOL_SOUND_FILE_DONE); }
    void SetSoundFileDone(bool abFlags) { SetBit(abFlags, BOOL_SOUND_FILE_DONE); }
    bool GetVoiceFileDone() const { return GetBit(BOOL_VOICE_FILE_DONE); }
    void SetVoiceFileDone(bool abFlags) { SetBit(abFlags, BOOL_VOICE_FILE_DONE); }
    bool GetInTempChangeList() const { return GetBit(BOOL_IN_TEMP_CHANGE_LIST); }
    void SetInTempChangeList(bool abFlags) { SetBit(abFlags, BOOL_IN_TEMP_CHANGE_LIST); }
    bool GetDoNotRunSayToCallBack() const { return GetBit(BOOL_DO_NOT_RUN_SAY_TO_CALLBACK); }
    void SetDoNotRunSayToCallBack(bool abFlags) { SetBit(abFlags, BOOL_DO_NOT_RUN_SAY_TO_CALLBACK); }
    void UpdateVoiceTimer(bool abForce);
    void RememberPackageStartLocation();
    void UpdatePackageStartLocation();
    ActorKnowledge * GetActorKnowledge(Actor * apTarget);
    ActorKnowledge * CreateActorKnowledge(Actor * apTarget);
    DetectionState * GetDetectionState(Actor * apTarget);
    DetectionState * RequestDetectionState(Actor * apTarget, DETECTION_PRIORITY aePriority);
    bool AddDetectionListener(Actor * apTarget, DetectionListener * apListener, DETECTION_PRIORITY aePriority);
    void RemoveDetectionListener(Actor * apTarget, DetectionListener * apListener);
    bool RequestLOS(Actor * apTarget, DETECTION_PRIORITY aePriority);
    bool Request360LOS(Actor * apTarget, DETECTION_PRIORITY aePriority);
    ACTOR_LOS_LOCATION RequestLOSLocation(Actor * apTarget, DETECTION_PRIORITY aePriority);
    int RequestDetectionLevel(Actor * apTarget, DETECTION_PRIORITY aePriority);
    int RequestVisualDetectionLevel(Actor * apTarget, DETECTION_PRIORITY aePriority);
    int RequestSoundDetectionLevel(Actor * apTarget, DETECTION_PRIORITY aePriority);
    DetectionLevels RequestDetectionLevels(Actor * apTarget, DETECTION_PRIORITY aePriority);
    void ForceDetect(Actor * apTarget, bool abForceLOS, float afTime);
    void ForceDetectEvent(Actor & arTarget, DETECTION_TYPE aeEventType, NiPoint3 & arEventLocation);
    bool CanDetectActor(Actor * apTarget);
    NiAVObject * CalculateLOS(const NiPoint3 & apTarget, NiPoint3 & arLOSLocation, float afFOV);
    bool CalculateLOS(const NiPoint3 & apTarget, float afFOV);
    ACTOR_LOS_LOCATION CalculateLOS(Actor * apTarget, float afFOV);
    bool CalculateLOS(TESObjectREFR * apTarget, const NiPoint3 & arLOSLocation, float afFOV);
    bool CalculateLOS(TESObjectREFR * apTarget, float afFOV);
    bool IsPointInViewCone(const NiPoint3 & arPoint, float afFOV) const;
    void CalculateViewDelta(const NiPoint3 & arPoint, float afHeight, float & arfHeadingDelta, float & arfLookingDelta) const;
    float CalculateViewDelta(const NiPoint3 & arPoint) const;
    bool IsPointInAimCone(const NiPoint3 & arPoint, float afFOV) const;
    bool IsPointInCurrentAimCone(const NiPoint3 & arPoint) const;
    float CalculateAimDelta(const NiPoint3 & arPoint) const;
    bool CanAimAtPoint(const NiPoint3 & arPoint, float afMaxRotation) const;
    bool IsPointInHeadingCone(const NiPoint3 & arPoint, float afLeftFOV, float afRightFOV) const;
    bool IsPointInHeadingCone(const NiPoint3 & arPoint, float afFOV) const;
    float CalculateHeadingDelta(const NiPoint3 & arPoint) const;
    void CalculateDetectionFormula(Actor & arTarget, DetectionData & arDetectionData);
    float CalculateDetectionRange(Actor & arTarget, float afDetectionLevel);
    float CalculateVisualDetectionRange(Actor & arTarget, float afTargetAngle, float afTargetVerticalAngle, float afDetectionLevel);
    float CalculateSoundDetectionRange(Actor & arTarget, bool ab360LOS, float afDetectionLevel);
    float CalculateNormalizedLightLevel() const;
    float GetHeadTrackConeAngle();
    Actor * FindMeleeTarget(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    bool IsTargetInAggroRadius(Actor * apTarget, ACTOR_AGGRO_RADIUS aeRadius);
    void RequestFlight();
    bool HasRequestedFlight();
    void StartFlight(FLY_STATE aeState);
    void StopFlight(bool abImmediate);
    void StartFlightAction();
    void ConfigureFlightActionCollision(bool abSetting);
    void StartHover();
    void RequestStopHover();
    bool HasRequestedStopHover();
    void StopHover();
    void SetFlying(bool abFlying);
    LANDING_TYPE GetFlightLandingRequestType();
    bool InitiateProceduralFlightCrashLanding();
    virtual void InitItemImpl();
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> & QMovementControllerNPC() const;
    void DestroyMovementController();
    void ForceMovementControllerToHigh();
    void ForceMovementControllerToNotHigh();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData & arData);
    bool QForceGreetingPlayer() const { return GetBit(BOOL_FORCE_GREETING_PLAYER); }
    void SetForceGreetingPlayer(bool abFlags) { SetBit(abFlags, BOOL_FORCE_GREETING_PLAYER); }
    void TurnOffHeadtracking();
    ActorMover * GetCurrentActorMover() const;
    void ScaleSkinBones(NiAVObject * apAlternate3D, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> * apAlternateMap);
    bool SetPathfindingGoal(TESObjectREFR * aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetPathfindingGoal(const NiPoint3 & aGoalLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspPathingRequest);
    bool SetPathfindingGoal(BSPathingLocation & aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetPathfindingGoalAndAngle(TESObjectREFR * apReference, float afTargetRadius, float afAngleTolerance, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetPathfindingGoalAndAngle(const NiPoint3 & aGoalLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, float afAngleToFace, float afTargetRadius, float afAngleTolerance, BSPathingAvoidNodeArray * apAvoidNodes);
    bool SetPathfindingFlee(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetPathfindingLOSGoal(const BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetPathfindingHide(const BSTSmartPointer<PathingRequestHide, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetPathfindingSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    bool SetPathfindingRequestAndPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath, bool abDoSplice);
    bool GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRetPathingRequest) const;
    bool GetCurrentPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetPathingSolution) const;
    bool RequestRotate(float aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arRequest, float afAngleTolerance);
    bool RequestRotate(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arRequest, float afAngleTolerance);
    bool RequestRotate(float aTargetPoint, float afAngleTolerance);
    bool RequestRotate(NiPoint3 aTargetPoint, float afAngleTolerance);
    bool RotateActor(float afTargetAngle, float afAngleTolerance);
    unsigned int CalcRestrictions(float afTime);
    void StopMoving(float afDecelerationMult);
    void ClearPath();
    void ForceRepath();
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const NiPoint3 & aGoalLocation, TESForm * apSpace, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes, bool abWalkingExitsOnly);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const NiPoint3 & aGoalLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes, bool bWalkingExitsOnly);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSPathingLocation & aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes, bool abWalkingExitsOnly);
    bool CalculatePredictedPathLocation(const float afLookAheadTime, BSPathingLocation & arOutPredictedLocation);
    void BuildRequestForAnalysisOnly(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSPathingLocation & aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray * apAvoidNodes);
    void MakeMovementParametersWalk(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & aspRetParameters);
    void MakeMovementParametersRun(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & aspRetParameters);
    bool GetCachedPathingLocation(BSPathingLocation & arPathingLocation) const;
    bool IsPathValid() const;
    bool IsPathingComplete() const;
    bool IsWaitingOnPath() const;
    bool IsPathing() const;
    bool IsStopping() const;
    bool IsWaitingForAvoidance() const;
    bool DidPathingFail() const;
    bool HasActivePath() const;
    bool IsOnWaterTriangle() const;
    bool IsOnInvalidTriangle() const;
    void SetLookAtTarget(float arPoint, float afAngleTolerance, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration);
    void SetLookAtTarget(const float afAngleToleranceCCW, const float afAngleToleranceCW, const NiPoint3 & arPoint, const float afNormalizedRotationSpeed, const float afNormalizedRotationAcceleration);
    void SetLookAtTarget(const NiPoint3 & arPoint, float afAngleTolerance, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration);
    bool HasLookAtTarget() const;
    bool CanLookAtTarget() const;
    bool GetLookAtTarget(NiPoint3 & arPoint) const;
    bool GetLookAtVector(NiPoint3 & arVector) const;
    float GetLookAtHeading() const;
    void ClearLookAtTarget();
    bool GetAnimationMovementState(BSFixedString & arState) const;
    void ModifyMovementTypeBasedOnAnimationState(Movement::TypeData & arInOutMovementTypeData) const;
    BGSMovementType::BaseMoveType GetCurrentMovementType() const;
    bool UseScreenSpaceMovement() const;
    bool ComputeDistanceFromPathAndGoal(const NiPoint3 & arLocation, TESObjectCELL * apCell, TESWorldSpace * apWorldSpace, DistanceFromPointToPathInfo & arRetDistanceInfo) const;
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation & arLocation, DistanceFromPointToPathInfo & arRetDistanceInfo) const;
    bool GetCurrentPathfindingGoal(BSPathingLocation & arRetLocation);
    bool GetCurrentPathfindingGoal(NiPoint3 & arRetLocation);
    NiPoint3 GetNextNodeLocation();
    unsigned int GetCurrentNodeIndex();
    bool GetNodeLocation(unsigned int aiIndex, NiPoint3 & arLocation);
    BSPathingLocation * GetFailedPathDestination();
    unsigned int FindClosestReachableLocation(const BSScrapArray<BSPathingLocation> & arLocations) const;
    bool ComputePathLookAtPoint(float afMinDist, float afMaxDist, float afTimeAhead, NiPoint3A & arOutLookAtPoint) const;
    bool GetWantKnockedDownMovementDelta();
    bool GetKnockedDownMovementDelta(NiPoint3 & aMovementDelta);
    void SetSpeakingAnimArchType(BGSKeyword * apAnimArchType);
    static int GetMoodValueFromEmotion(int);
    void ActivatedReference(TESObjectREFR * apRef, TESBoundObject * apObject, int aiCount, bool abActivatedScriptOnly);
    float CalculateCachedRadius() const;
    float CalculateCachedWidth() const;
    float CalculateCachedLength() const;
    float CalculateCachedForwardLength() const;
    float CalculateCachedDPS() const;
    float CalculateCachedEyeLevel() const;
    void PrecalculateCachedValues();
    void SetAllowWarpOnFailureInDialogue(bool aValue);
    static void MessageMapInitSDM();
    static void MessageMapKillSDM();
    BSContainer::ForEachResult OnWarpActor(const MovementMessageWarpToLocation & arWarpToLocation);
    BSContainer::ForEachResult OnActivateDoor(const MovementMessageActivateDoor & arActivateDoor);
    BSContainer::ForEachResult OnMovementBlocked(const MovementMessageBlocked &);
    BSContainer::ForEachResult OnPlayIdle(const MovementMessagePlayIdle & arPlayIdleMessage);
    BSContainer::ForEachResult OnActorCollision(const MovementMessageActorCollision & arCollision);
    BSContainer::ForEachResult OnNewPath(const MovementMessageNewPath & arNewPathMessage);
    BSContainer::ForEachResult OnUpdateRequestImmediate(const MovementMessageUpdateRequestImmediate & arUpdateRequestImmediateMessage);
    BSContainer::ForEachResult OnPathComplete(const MovementMessagePathComplete & arPathCompleteMessage);
    BSContainer::ForEachResult OnPathFailed(const MovementMessagePathFailed & arPathFailedMessage);
    BSContainer::ForEachResult OnFreezeDirection(const MovementMessageFreezeDirection & arFreezeDirectionMessage);
    BSContainer::ForEachResult OnSetStaticPath(const MovementMessageSetStaticPath & arSetStaticPathMessage);
    BSContainer::ForEachResult OnJump(const MovementMessageJump & arJumpMessage);
    BSContainer::ForEachResult OnApproachDoor(const MovementMessageApproachingDoor & arApproachingDoor);
    BSContainer::ForEachResult OnWarpActorMultiple(const MovementMessageWarpToMultiple & arWarpToMultiple);
    BSContainer::ForEachResult OnPathCleared(const MovementMessagePathCleared &);
    BSContainer::ForEachResult OnCombatPathMovementMessage(const CombatPathMovementMessage & arMessage);
    BSContainer::ForEachResult ProcessMessage(const MovementMessage & arMessage);
    unsigned int SetPathfindingGoalWithEvent(TESObjectREFR & arReference, float afSpeedPercent);
    MagicCaster *GetMagicCaster(const BGSEquipSlot *apSpell) { return GetMagicCaster(GetMagicCastingSource(apSpell)); }
    virtual MagicCaster * GetMagicCaster(MagicSystem::CastingSource apSpell);
    MagicCaster * GetMagicCaster(MagicItem * apSpell);
    const BGSEquipSlot * GetMagicEquipSlot(MagicSystem::CastingSource aeSource) const;
    MagicSystem::CastingSource GetMagicCastingSource(BGSEquipIndex apEquipSlot) const;
    MagicSystem::CastingSource GetMagicCastingSource(const BGSEquipSlot * apEquipSlot) const;
    void ClearMagicCasters();
    MagicCaster * GetMagicCasterAt(MagicSystem::CastingSource aeSource);

    template <class Visitor>
    void ForEachMagicCaster(Visitor &visitor) {
        bool bcontinue = true;
        for (unsigned int i = 0; i < MagicSystem::CASTING_SOURCE_COUNT && bcontinue; ++i)
            bcontinue = visitor(pMagicCastersA[i]);
    }

    template <class Visitor>
    void ForEachCastingSource(Visitor &visitor) {
        bool bcontinue = true;
        for (MagicSystem::CastingSource esource = MagicSystem::LEFT_HAND; esource < MagicSystem::CASTING_SOURCE_COUNT; ++esource) {
            if (bcontinue)
                bcontinue = visitor(esource);
        }
    }

    void RemoveCastPower(SpellItem * apPower);
protected:
    void AddCastPower(SpellItem * apPower, float afTimeRemaining);
public:
    void AddCastPower(SpellItem * apPower);
    virtual float CheckResistance(const MagicItem * apSpell, EffectItem * apEffect, TESBoundObject * apSource) const;
    AimModel * GetAimModel(BGSEquipIndex aEquipIndex) const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY & arePriority) const;
    BSNonReentrantSpinLock & QAddingToOrRemovingFromScene() { return AddingToOrRemovingFromScene; }
protected:
    void DoReset3D(bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags);
    void DoApplyCriticalStage();
    void DoTriggerPain(bool abVoice, bool abBlur);
    void DoHitMe(const HitData & arData);
    void DoMeleeAttack(BGSEquipIndex aEquipIndex, bool abInCombatAttack);
    virtual void EffectAdded(ActiveEffect * apEffect);
    virtual void EffectRemoved(ActiveEffect * apEffect);
    virtual bool CheckAbsorb(Actor * apCaster, MagicItem * apSpell, const EffectItem * apEffectItem);
public:
    bool IsInCastPowerList(SpellItem * apPower) const;
    void SaveCastPowers(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadCastPowers(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual TESObjectREFR *GetTargetStatsObject() { return this; }
    void Eat(TESBoundObject * apFood, unsigned int auiStackID);
    void RemoveCastScroll(TESBoundObject *, MagicSystem::CastingSource);
    bool CanCastWornEnchantment(EnchantmentItem * apEnchantment);
    bool CanCastAllWornEnchantments(TESBoundObject * apObject, const ExtraDataList * apExtra);
    void CheckEquipWornEnchantment(const BGSObjectInstance & arObject, const ExtraDataList * apExtra);
    void RefreshEquippedActorValueCharge(const BGSObjectInstance & arObject, BGSEquipIndex aEquipIndex);
    void CastPermanentMagic(bool abActorBase, bool abEvery);
    void DispelPermanentMagic(bool abActorBase, bool abRace, bool abEvery, bool abWorn, bool abNow);
    void PreloadPermanentMagic();
    void UnloadPermanentMagic();
    void InterruptCast(bool abRefund);
    bool IsCasting(MagicItem * apSpell);
    unsigned char WhoIsCasting();
    bool ShouldRestoreActionPoints();
    bool DualCastSpell(TESObjectREFR * apTarget);
    void SetDualCasting(bool abVal);
    bool GetIsDualCasting() const;
    bool GetCanDualCast();
    void ApplySpell(SpellItem *, Actor *, TESBoundObject *);
    bool HasCastableSpell(MagicSystem::CastingSource aeWhichHand) const;
    MagicItem * QSelectedSpell(MagicSystem::CastingSource aeWhichHand) { return pSelectedSpell[aeWhichHand]; }
    void SetSelectedSpell(MagicSystem::CastingSource aeWhichHand, MagicItem * apSelectedSpell);
    void DeselectSpell(MagicItem * apSpell);
    void SetSelectedPower(TESForm * apPower);
    TESForm * QSelectedPower() const;
    SpellItem * GetSelectedSpellPower() const;
    bool IsImmune(const BGSDamageType & arDamageType);
    void HandleMustStopTrigger();
    bool WouldSpellKill(Actor * apCaster, MagicItem * apSpell, bool abDualCast, float & arfWhen, float & arfDamage, bool abIncludeArea);
    NiNode * GetMagicNodeForEffect(ActiveEffect * apActiveEffect);
    void ReAddCasterLights(ShadowSceneNode & arShadowSceneNode);
    bool GetCanDoFavorFlag() const;
    void ForEachSpell(Actor::ForEachSpellVisitor & arVisitor);
    bool HasSpell(SpellItem * apSpell);
    void HandleCastingAudioVisuals(MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
    void UpdateMagic(float afDelta);
    virtual bool AddTarget(MagicTarget::AddTargetData & arData);
    virtual bool MagicTargetIsActor() { return true; }
    MagicSystem::WardState GetWardState() const;
    void SetWardState(MagicSystem::WardState eState);
    float GetMaxWardPower() const;
    void SetMaxWardPower(float afVal);
    virtual MagicTarget * GetMagicTarget();
    virtual bool CanAddActiveEffect() const;
    virtual ActiveEffectList * GetActiveEffectList();
    void StartBeingSummoned();
    void BeginSummonBehavior();
    void InitCommandedActor(Actor * apCommander, ActiveEffect * apActiveEffect);
    void UpdateCommandedActor(Actor * apCommander, ActiveEffect * apActiveEffect);
    void CleanupCommandedActor(ActiveEffect * apActiveEffect);
    void TransferCommandedActor(Actor * apNewCommander);
    ActiveEffect * CheckSummonedActor(bool abDispel);
    virtual void InvalidateCommandedActorEffect(ActiveEffect * apEffect);
    virtual float GetActorValue(const ActorValueInfo & arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo & arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo & arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo & arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo & arInfo, float afDelta);
    virtual void RestoreActorValue(const ActorValueInfo & arInfo, float afAmount);
    void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo & arInfo, float afDelta, Actor * apSource);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo & arInfo, float afDelta);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo & arInfo) const;
    void HandleActorValueModified(const ActorValueInfo & arInfo, float afOriginalValue, float afDelta, Actor * apSource);
    bool GetBaseActorValueDirect(const ActorValueInfo & arInfo, float & arResult) const {
        return AVStorage.GetBaseValueAt(arInfo, arResult);
    }
    void SetBaseActorValueDirect(const ActorValueInfo & arInfo, float afValue) { AVStorage.SetBaseActorValue(arInfo, afValue); }
    const Modifiers * GetModifiers(const ActorValueInfo & arInfo) const;
    Modifiers * AddModifiers(const ActorValueInfo & arInfo);
    void DeleteModifiers(const ActorValueInfo & arInfo);
    bool IsParalyzed() const { return static_cast<unsigned int>(m_uFlags) >> 31 != 0; }
    bool IsInvisible() const;
    bool WouldKill(float afDamage);
    float GetBleedoutTimer() const;
    float GetBleedoutMaxHealth() const;
    virtual BGSDialogueBranch * GetExclusiveBranch() const { return pExclusiveBranch; }
    virtual void SetExclusiveBranch(BGSDialogueBranch * apExclusiveBranch) { pExclusiveBranch = apExclusiveBranch; }
    TESAmmo * GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    bool IsHorse() const;
    bool IsMount() const { return (uiFlags & 0x2) ? true : false; }
    bool QSupportsMountDirectControl() const;
    bool QMountCanEnterCombat() const;
    void SetIsMount(bool abFlags) {
        if (abFlags)
            uiFlags |= BOOL_PROCESS_ME;
        else
            uiFlags &= ~BOOL_PROCESS_ME;
    }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetRiderHandle() const;
    bool GetMount(NiPointer<Actor> & arspMount) const;
    bool GetRider(NiPointer<Actor> & arspRider) const;
    bool Mount(Actor * apMount, bool abQuick);
    bool Dismount(INTERACTION_EXIT aeExitType);
    bool IsMountable(const Actor * apMount, bool abInstant);
    bool IsDismountable();
    bool IsOnMount() const { return !GetFlag(BOOL_IS_A_MOUNT) && QExtra().HasExtra(EXTRA_ACTOR_INTERACTION); }
    bool IsOnFlyingMount() const;

    bool IsSeatedOnMount() const {
        return QInteractingState() == IS_INTERACTING && QExtra().HasExtra(EXTRA_ACTOR_INTERACTION);
    }

    bool IsBeingRidden() const { return GetFlag(BOOL_IS_A_MOUNT) && QExtra().HasExtra(EXTRA_ACTOR_INTERACTION); }
    bool IsBeingRiddenBy(Actor * apActor) const;
    void FindHorsetoRideOnLoad();
    const Actor & GetControllingActor() const;
    bool GetControllingActor(NiPointer<Actor> & arspActor);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetInteractionHandle() const;
    bool SeatAvailableOnMount(const Actor * apMount) const;
    bool InitiateMountPackage(Actor * apMount);
    bool InitiateDismountPackage();
    void InitiateClearMountPosition();
    void InitiateClearPowerArmorExit();
    static void MoveMountToMarker(Actor & arMount, TESObjectREFR & arMarker);
    bool PlaceMountAtClosestMountMarker(Actor * apMount);
    void HandleFailedInteractionPackage();
    void CreateAndAssignInteraction(Actor & arMount, BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteractionOut);
    bool IsSeatOccupied(BGSKeyword * apSeatKeyword);
    bool IsPassengerOnMount() const;
    void UpdateExtraArrows3D(bool abFade);
    void RemoveExtraArrows3D();
    bool IsUndead();
    bool IsNPC();
    bool RefreshItemCharge(TESBoundObject *);
    bool CanUseMount() const;
    unsigned int GetSoul();
    SOUL_LEVEL GetSoulLevel();
    bool TrapSoul(Actor * apTarget);
    void DispelAlteredStates(EffectArchetypes::ArchetypeID aeException);
    void CalculateGuard();
    void CalculateMount();
    bool CanHeadTrack(const TESObjectREFR & arRef, bool abCheckLineOfSight);
    void StartKillMove(Actor * apAttacker);
    void EndKillMove();
    bool InKillMove() const;
    void StartDeferredKill(bool abFromScript);
    void AddDeferredKill();
    void EndDeferredKill(bool abFromScript);
    bool IsDeferredKill();
    void NotifyActorLoaded(Actor * apActor);
    TESFaction * QVendorFaction() const { return pVendorFaction; }
    void ClearVendorFaction() { pVendorFaction = 0; }
    void InitValues();
    void PreloadRaceData(TESRace * apRace);
    void UnloadRaceData();
    void SwitchRace(TESRace * apRace, bool abTemporary, bool abCastPermanentMagic);
    void SetHasChargenSkeleton(bool abChargen, bool abSetUpdateFlag);
    bool GetHasChargenSkeleton() const { return GetFlag2(BOOL_CHARGEN_SKELETON); }
    bool QRaceSwitchPending() const { return bRaceSwitchPending; }
    void SetRaceSwitchPending(bool abVal) { bRaceSwitchPending = abVal; }
    void ClearCachedActorValues(bool abResetBaseValues);
    void PreDeleteCachedActorValues();
    void HandleUpdatePlayerLevel();
    unsigned char GetMobilityCrippled() const;
    void DoCombatSpellApply(MagicItem & arSpell, TESObjectREFR * apTarget);
    bool IsAimModifierActive() const;
    bool GetCurrentAimAngles(float & arfHeading, float & arfLooking) const;
    float GetAimHeading() const;
    float GetAimLooking() const;
    void GetAimVector(NiPoint3 & arAimVector) const;
    float GetDesiredAimHeading() const;
    float GetDesiredAimLooking() const;
    float GetActualAimHeading() const;
    float GetActualAimLooking() const;
    void SetMaximumAimHeadingAngles(float afHeadingMaxLeft, float afHeadingMaxRight);
    bool GetMaximumAimHeadingAngles(float & arfHeadingMaxLeft, float & arfHeadingMaxRight) const;
    bool GetMaximumAimLookingAngles(float & arfLookingMaxDown, float & arfLookingMaxUp) const;
    bool GetMaximumAimAngles(float & arfHeadingMaxLeft, float & arfHeadingMaxRight, float & arfLookingMaxDown, float & arfLookingMaxUp) const;
    bool GetFreezeGraphLocomotionChannel() const;
    void FreezeGraphLocomotionChannel(bool abFreeze);
    bool GetFreezeGraphLocomotionEvents() const;
    void FreezeGraphLocomotionEvents(bool abFreeze);
    void ResetTweenerReferenceFrame();
    void InitTweeningCorrection();
    bool IsTweenerActive() const;
    float GetTweenerTimeRemaining() const;
    bool ShouldEscortPlayerToRef(TESObjectREFR & arMarker);
    void PostReanimate();
    void ReDressIfNeeded(bool abDontAddOutfit);
    void ForceUpdateCachedMovementType();
    const BGSMovementType * GetMovementType() const;
    bool ComputeCurrentMovementType(Movement::TypeData & arRetMovementTypeData) const;
    bool ComputeCurrentMaxSpeeds(Movement::MaxSpeeds & arRetMaxSpeeds) const;
    bool SetSwimming(bool abTF);
    bool SetFlyState(FLY_STATE aeState);
    bool SetWantSprinting(bool abTF);
    bool GetWantSprinting() const;
    virtual bool SetWeaponMagicDrawn(bool abDrawn);
    bool SetWantCasting(unsigned int aeHand, bool abTF);
    bool GetBlocking() const;
    bool IsAttackReady() const;
    bool IsLeftCastReady() const;
    bool IsRightCastReady() const;
    bool IsEquipReady() const;
    bool GetMoving() const;
    bool GetTurning() const;
    bool GetHadTimeToFindPathErrors() const;
    bool GetGraphSprinting() const;
    float GetDesiredSpeed() const;
    float GetDirection() const;
    float GetPitch() const;
    float GetRoll() const;
    float GetPitchSpeed() const;
    bool GetLookAt() const;
    const NiPoint3 & GetLookAtLocation() const;
    PROCESS_TYPE GetProcessLevel() const;
    bool SetupTweenerForNextIdleTargetLocAndOrient(IdleResultMovementData * arIdle, const NiPoint3 & arTargetLocation, const NiPoint3 & arTargetOrient);
    bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm & arIdle, const NiPoint3 & arTargetLocation, const NiPoint3 & arTargetOrient);
    bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm & arIdle, const SubgraphIdentifier & arSubGraphID, const NiPoint3 & arTargetLocation, const NiPoint3 & arTargetOrient);
    void ClearTweenerData();
    void SetCheckAddEffectDualCast(bool abVal) {
        if (abVal)
            uiFlags |= BOOL_GUARD;
        else
            uiFlags &= ~BOOL_GUARD;
    }
    bool QCheckAddEffectDualCast() const { return GetFlag(BOOL_CHECK_ADD_EFFECT_DUAL_CAST); }
    void HandleKillBlowRecharge(Actor * apTarget, TESBoundObject * apItemUsed, MagicItem * apEnchantment, MagicSystem::CastingSource aeWhichHand);
    bool CanUseCover() const;
    bool CanEnterCover() const;
    bool EnterCover(ACTOR_STANCE aeCoverStance, bool abDirection, const NiPoint3 & arCoverLocation, float afCoverDirection);
    bool ExitCover();
    bool IsMirrored() const;
    void SetStance(ACTOR_STANCE aeStance);
    ActorStance GetFullStance() const;
    bool GetCurrentFireLocation(BGSEquipIndex aEquipIndex, NiPoint3 & arFireLocation) const;
    bool GetFireLocationOffset(BGSEquipIndex aEquipIndex, const ActorStance & arStance, const NiPoint2 & arAimAngles, NiPoint3 & arFireLocationOffset) const;
    float GetFireLocationHorizontalOffset(BGSEquipIndex aEquipIndex, const ActorStance & arStance) const;
    float GetFireLocationVerticalOffset(BGSEquipIndex aEquipIndex, const ActorStance & arStance) const;
    bool GetStanceLocation(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance & arStance, const NiPoint3 & arActorLocation, const NiPoint3 & arActorRotation, NiPoint3 & arStanceLocation) const;
    bool GetStanceLocationOffset(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance & arStance, NiPoint3 & arStanceLocationOffset) const;
    float GetStanceLocationHeight(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance & arStance) const;
    void GetStanceLookingLocation(const ActorStance & arStance, const NiPoint3 & arActorLocation, const NiPoint3 & arActorRotation, NiPoint3 & arLookingLocation) const;
    void SetGunState(GUN_STATE aeState, bool abVal);
    bool PerformAction(BGSAction * auiAction, TESObjectREFR * apTarget);
    bool PerformAction(unsigned int auiAction, TESObjectREFR * apTarget);
    bool CanUseGunState(GUN_STATE aeGunState) const;
    bool ChangeGunState(GUN_STATE aeGunState);
    virtual void UnequipArmorFromSlot(BIPED_OBJECT aeBipedObject, bool aMarkAsReequippable);
    bool GetPlayerActivated();
    bool GetAllowPickpocket() const;
    void RewardExperience(float afAmount, bool abDirect, TESObjectREFR * apActionTarget, TESObjectWEAP * apKillWeapon);
    virtual TESRace * GetVisualsRace() const;
    const ActorValueInfo & GetActionCostActorValue() const;
    bool IsCrippled(const ActorValueInfo * apActorValue) const;
    bool IsCrippled() const;
    bool ShouldApplyHelmetAudioEffect() const;
    bool ShouldBeAvoided() const;
    bool ShouldCutNavmesh() const;
    virtual void OnHeadInitialized();
    void ChangeFaceArchetypeExpression(BGSKeyword * apKeyword);
    void SetFaceToArchetypeExpression();
    static void CarryWeightModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void SpeedMultModifiedCallback(Actor * apActor, const ActorValueInfo & arInfo, float afOriginalValue, float afDelta, Actor * apActorSource);
    static void WeapReloadSpeedModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void SpeedAffectingValueModified(Actor * apActor);
    static void HealthModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void APModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void ItemChargeModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void StaminaModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void FatigueModifiedCallback(Actor * apActor, const ActorValueInfo & arInfo, float afOriginalValue, float afDelta, Actor * apActorSource);
    static void RadsModifiedCallback(Actor * apActor, const ActorValueInfo & arInfo, float afOriginalValue, float afDelta, Actor * apActorSource);
    static void ExperienceModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void WardPowerModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void ParalysisModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void ArmorSkillModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void InvisibilityModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void ConfidenceModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void DamageResistanceModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void TelekinesisModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void CombatHealthRegenMultModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void DragonSoulsModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void BlockFlyingModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    static void ConditionModifiedCallback(Actor * apActor, const ActorValueInfo & arInfo, float afOriginalValue, float afDelta, Actor * apActorSource);
    static void SPECIALModifiedCallback(Actor *, const ActorValueInfo &, float, float, Actor *);
    void NotifyOfActorValueChanged(const ActorValueInfo & arValueInfo);
    bool ShouldRotateToTrack();
    void OnCrippleLimb(BGSBodyPart * apBodyPart);
    void GetWeight(NiPoint3 & arkWeight) const;
    void ProcessScriptedEquip(TESBoundObject * apObj, bool abEquipLockState, bool abSilent);
protected:
    void ConstructorInitialize(bool abAddToProcessList);
    void FindMissedPackages(BSScrapArray<TESPackage *> & arInput, BSScrapArray<TESPackage *> & arReturn, PackageDating aStartDate, const PackageDating & arEndDate, DAYS_OF_THE_WEEK aeDay, TESObjectREFR * apLinkedRef) const;
    void ResetDerivedActorValues();
    void ClearBaseSkillsAndAttributes();
    virtual bool HasKeywordHelper(const BGSKeyword * apKeyword, const TBO_InstanceData * apData) const;
    void DeletePerks();
    Modifiers * GetLocalModifiers(const ActorValueInfo & arInfo) const;
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
    void RemoveTorch(BGSEquipIndex aEquipIndex);
    void UpdateSceneGraph(bool abSkipQueue);
    bool QDelayUpdateScenegraph() const { return GetBit(BOOL_DELAY_UPDATE_SCENEGRAPH); }
    void SetDelayUpdateScenegraph(bool abFlag) { SetBit(abFlag, BOOL_DELAY_UPDATE_SCENEGRAPH); }
    void CanSpeak();
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimGraph);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgr);
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimGraph) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & arspAnimGraph);
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> > & arChannelA);
    virtual bool ShouldUpdateAnimation() const;
    virtual void ModifyInitialAnimationStateImpl(const bool abAllowWhileLoadingC);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspNewAnimGraphMgr, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspOldAnimGraphMgr);
    virtual void EventSuccessfullyProcessed();
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A & arMoveDelta, const NiPoint3 & arAngleDelta);
    void ApplyTweenerOutput(const MovementTweenerOutputData & arTweenerOutput, float afDelta, NiPoint3 & arMoveDelta, NiPoint3 & arAngleDelta);
    bool ComputeMovementType(const BGSMovementType * apBaseType, Movement::TypeData & arRetMovementTypeData) const;
    virtual BSEventNotifyControl ProcessEvent(const bhkCharacterStateChangeEvent & arEventC, BSTEventSource<bhkCharacterStateChangeEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const bhkNonSupportContactEvent & arEventC, BSTEventSource<bhkNonSupportContactEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const bhkCharacterMoveFinishEvent & arEventC, BSTEventSource<bhkCharacterMoveFinishEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent & arEventC, BSTEventSource<BSTransformDeltaEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const BSSubGraphActivationUpdate & arEventC, BSTEventSource<BSSubGraphActivationUpdate> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event & arEventC, BSTEventSource<BGSInventoryListEvent::Event> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const BSMovementDataChangedEvent & arEventC, BSTEventSource<BSMovementDataChangedEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent & arEventC, BSTEventSource<BSAnimationGraphEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const BSActiveGraphIfInactiveEvent & arEventC, BSTEventSource<BSActiveGraphIfInactiveEvent> * apSrc);
    static void OnAnimationGraphUpdated(void *);
    void ReparentWeaponHelper(const TESObjectWEAP * apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & arspBiped);
    void EquipObject(const BGSObjectInstance & arObject, ObjectEquipParams & arParams);
    void UnequipObject(TESBoundObject * apObject, ObjectEquipParams & arParams);
    void AttackedBy(Actor * apAttacker, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, EffectItem * apEffectItem);
    void CombatHit(Actor * apTarget, BGSEquipIndex aEquipIndex, Projectile * apProjectile);
    Actor * ObjectHit(BGSEquipIndex aEquipIndex);
    void DoWeaponKillForce(Actor * apAggressor, float afDamage, float afForceMultiplier, const NiPoint3 & arHitDirection, const NiPoint3 & arHitLocation, bool abRanged, const HitData * apHitData);
    void DoWeaponKillForce(const HitData & arData, bool abRanged);
    bool GetEVPBuffered() const { return GetBit(BOOL_EVP_BUFFERED); }
    void SetEVPBuffered(bool abFlags) { SetBit(abFlags, BOOL_EVP_BUFFERED); }
    bool GetResetAI() const { return GetBit(BOOL_RESET_AI); }
    void SetResetAI(bool abFlags) { SetBit(abFlags, BOOL_RESET_AI); }
    virtual void AddWornOutfitImpl(BGSOutfit * apOutfit, bool abQueueItem);
    virtual bool AddWornItem(TESBoundObject * apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    void RemoveActorWornItem(const InventoryInterface::Handle & arhItem, int auiNumber, unsigned int auiStackID, BGSEquipIndex aEquipIndex, bool abForceEquip);
    virtual void SendContainerChangedEvent(const TESObjectREFR * apOldContainer, const TESObjectREFR * apNewContainer, const TESBoundObject * apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    float GetUpdateTimeSinceLastUpdate();
    float ComputeTargetDesirability(TESObjectREFR * apRef);
    void GetBestDefaultHeadTrackTarget(NiPointer<TESObjectREFR> & aspCurrentBestTarget);
    float GetMaxHeadTrackDistance() const;
    float GetMaxHeadTrackDistanceFromPC() const;
    void UpdateCastPowers(float afElapsedTime);
    void DeleteCastPowers();
    void AdjustSpeedToSyncToFurnitureEntry(float & arfSpeedToAdjust);
    bool GetFlag(Actor::BOOL_FLAGS aeVal) const { return uiFlags & (1 << aeVal) ? true : false; }
    void SetFlag(Actor::BOOL_FLAGS aeVal, bool abVal) {
        if (abVal)
            uiFlags |= 1 << aeVal;
        else
            uiFlags &= ~(1 << aeVal);
    }
    void ClearFlag(Actor::BOOL_FLAGS aeVal) { uiFlags &= ~(1 << aeVal); }
    bool GetFlag2(Actor::BOOL_FLAGS2 aeVal) const { return uiMoreFlags & (1 << aeVal) ? true : false; }
    void SetFlag2(Actor::BOOL_FLAGS2 aeVal, bool abVal) {
        if (abVal)
            uiMoreFlags |= 1 << aeVal;
        else
            uiMoreFlags &= ~(1 << aeVal);
    }
    void ClearFlag2(Actor::BOOL_FLAGS2);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
    virtual void DoGetRotationSpeed(NiPoint3 & arOutRotationSpeed) const;
    void UpdateSprinting();
    virtual bool SetInIronSightsImpl(bool abSighted);
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation & arRetLocation) const;
    virtual void DoGetLocation(NiPoint3 & arRetLocation) const;
    virtual void DoGetEulerAngles(NiPoint3 & arRetAngles) const;
    virtual void DoGetMovementRotation(NiPoint3 & arRetMovementRotation) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds & arRetMaxSpeeds) const;
    virtual float DoGetMovementHeight() const;
    virtual float DoGetMovementPitch() const;
    virtual void DoGetLookingLocation(NiPoint3 & arLocation) const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & aspParameters) const;
    virtual const IMovementParameters & DoGetDefaultMovementParameters() const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetFlightAngleGain() const;
    virtual IMovementState::CHARACTER_STATE DoGetCharacterState() const;
    virtual bool DoGetUseVelocityObstacles() const;
    virtual unsigned int DoGetCollisionFilter() const;
    virtual bool DoCanRotate() const;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest) const;
    virtual void DoGetFaceTargetSource(NiPoint3 & arLocation, NiPoint3 & arOrientation) const;
    virtual bool DoGetFaceTargetAllowRoll() const;
    virtual bool DoShouldDecelerateToStop(const float afCurrentSpeedC, float & arfNonDecelerateStopDistance) const;
    virtual void DoGetMaxAngles(NiPoint3 & arMaxAngles) const;
    virtual bool DoIsHovering() const;
    void ModifyMovementTypeBasedOnCurrentState(Movement::TypeData & arInOutMovementTypeData) const;
    void IntegrateFactionArrays(BSTSmallArray<TESFaction *, 128> & arOutArray) const;
    float GetSpeedBaseFromMoveMode(bool abForceFast, bool abForceSlow) const;
    float CalcEquippedWeight();
    template <class T>
    void AlterActorValue(const ActorValueInfo &arInfo, T &arFunctor, Actor *apSource);
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> * GetBoneScaleMap(bool abRecreate, NiAVObject * apAlternate3D);
    float GetActorValueUncached(const ActorValueInfo & arInfo) const;
    void SetCachedActorValueDirty(const ActorValueInfo & arInfo);
    float GetUncachedPermanentActorValue(const ActorValueInfo & arInfo) const;
    float GetDamagedActorValueRegenDelay(const ActorValueInfo & arInfo) const;
    static void CheckActorValueDamaged(Actor * apActor, const ActorValueInfo & arInfo, float afOriginalValue, float afDelta);
    void CheckActorValueDamaged(const ActorValueInfo & arInfo);
    void DoSetSelectedSpell(MagicSystem::CastingSource aeWhichHand, MagicItem * apSelectedSpell);
    void SetParalyzed(bool abParalyzed) { SetBit(abParalyzed, BOOL_PARALYZED); }
    Actor * FindHorsetoRide(bool abSteal);
    bool CheckBleedout(Actor * apAttacker, float afCurrentHealth);
    void UpdateBleedout(float afDelta);
    void HandleBleedoutHealthModification(float afOriginalHealth, float afDelta);
    void SetBleedoutTimer(float afBleedoutTimer);
    void SetBleedoutRate(float afBleedoutRate);
    float GetBleedoutRate() const;
    void SetBleedoutMaxHealth(float afValue);
    void SetBleedoutAttacker(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahAttacker);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetBleedoutAttacker() const;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr);
    virtual bool NotifyAnimationGraphImpl(const BSFixedString & arEventName);
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int & arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool & arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, float & arOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString & aGraphVarId, float & arOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString & aGraphVarId, int & arOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString & aGraphVarId, bool & arOut) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgrC) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgrC);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgrC);
    virtual void DoPostAnimationChannelUpdate();
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData & arUpdateData);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> & arBehaviorRootA) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString & arRootNameReplacement) const;
    virtual bool GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> & arBehaviorRootA) const;
    void PollDefaultArchetypeChange(const bool abForceChangeC);
    void PollItemEquip(const bool abForceEquipC);
    void SetupGraphTweener(const NiPoint3 & arTargetLocation, const NiPoint3 & arTargetOrient);
    void Repath(bool aSkipIfComplete);
    void StartFlightActionEntry();
    bool GetBribed() const { return GetFlag(BOOL_BRIBED_BY_PLAYER); }
    void SetBribed(bool abFlag) {
        if (abFlag)
            uiFlags |= BOOL_DO_NOT_RUN_SAY_TO_CALLBACK;
        else
            uiFlags &= ~BOOL_DO_NOT_RUN_SAY_TO_CALLBACK;
    }
    void CancelTeleportPathFadeOut();
    void ForceMovementControllerActive(bool abForceToHigh);
    virtual void GetPhysicsTransform(NiTransform & arOutTransform) const;
public:
    static bool bAllPointsVisible;
    static const unsigned int uiTypeID = ACHR_ID;
protected:
    NiTFlags<unsigned int, Actor> m_uFlags;  // 0x2d0
public:
    float fUpdateTargetTimer;  // 0x2d4
protected:
    NiPoint3 EditorLocCoord;  // 0x2d8
    NiPoint3 EditorLocRot;  // 0x2e4
    TESForm * pEditorLocForm;  // 0x2f0
    BGSLocation * pEditorLocation;  // 0x2f8
    AIProcess * pCurrentProcess;  // 0x300
    ActorMover * pActorMover;  // 0x308
    BGSKeyword * pSpeakingAnimArchType;  // 0x310
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;  // 0x318
    TESPackage * pInitialPackage;  // 0x320
    CombatController * pCombatController;  // 0x328
    TESFaction * pVendorFaction;  // 0x330
    ActorValueStorage AVStorage;  // 0x338
    BGSDialogueBranch * pExclusiveBranch;  // 0x370
    ACTOR_CRITICAL_STAGE eCriticalStage;  // 0x378
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;  // 0x37c
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;  // 0x380
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;  // 0x384
    float fCheckMyDeadBodyTimer;  // 0x388
    float fVoiceTimer;  // 0x38c
    float fVoiceLengthTotal;  // 0x390
    float fUnderWaterTimer;  // 0x394
    int iThiefCrimeStamp;  // 0x398
    int iActionValue;  // 0x39c
    float fTimeronAction;  // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer;  // 0x3a4
    unsigned int iIntimidateBribeDayStamp;  // 0x3a8
    float fEquippedWeight;  // 0x3ac
    BSTSmallArray<SpellItem *, 1> AddedSpellsA;  // 0x3b0
    ActorMagicCaster * pMagicCastersA[4];  // 0x3c8
    MagicItem * pSelectedSpell[4];  // 0x3e8
    CastPowerItem * pCastPowerItems;  // 0x408
    TESForm * pSelectedPower;  // 0x410
    TESRace * pRace;  // 0x418
    Perks * pPerks;  // 0x420
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;  // 0x428
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;  // 0x430
    BSReadWriteLock PerkArrayLock;  // 0x434
    unsigned int uiFlags;  // 0x43c
    unsigned int uiMoreFlags;  // 0x440
    Modifiers HealthModifiers;  // 0x444
    Modifiers ActionPointsModifiers;  // 0x450
    Modifiers StaminaModifiers;  // 0x45c
    Modifiers RadsModifiers;  // 0x468
    float fLastUpdate;  // 0x474
    unsigned int iLastSeenTime;  // 0x478
    float fArmorRating;  // 0x47c
    float fArmorBaseFactorSum;  // 0x480
    unsigned int nVisFlags : 4;  // 0x484
    bool bRaceSwitchPending : 1;  // 0x488
    char cSoundCallBackSet;  // 0x489
    bool bTrespassing;  // 0x48a
};
