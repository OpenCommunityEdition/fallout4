#pragma once
#include <limits.h>
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscrc32.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actordef.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aitimer.h"
#include "bsanimation/animationstancedata.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/procedure.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/packagedefs.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class AITimeStamp;
class ActiveEffect;
class ActiveEffectList;
class Actor;
struct BSAnimationGraphEvent;
class ActorPackageData;
class ActorStance;
class ActorValueInfo;
class AimModel;
class BGSAnimationSequencer;
class BGSAttackData;
class BGSBodyPartData;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSListForm;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSPerk;
class BGSPerkEntry;
class BGSSaveFormBuffer;
class BGSSoundDescriptorForm;
class BGSSoundKeywordMapping;
class BGSSoundOutput;
class BSAnimationGraphManager;
class BSAnimationGraphVariableCache;
class BSCloneReserver;
class BSClothExtraData;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSFixedString;
class BSFixedStringCS;
class BSLightingShaderProperty;
class BSPathingLocation;
class BSSoundHandle;
class BSTArrayHeapAllocator;
class BipedAnim;
class Crime;
class DialogueItem;
class DialogueResponse;
class EquippedItem;
class EquippedItemData;
class EquippedWeapon;
class EquippedWeaponData;
class ExtraAnimGraphPreload;
class GuardActorPackageData;
class HitData;
class IAIWorldLocation;
class IAnimationStanceData;
class IKeywordFormBase;
class IVisitProcedures;
class LipSynchAnim;
class MagicItem;
class MuzzleFlash;
class NiAVObject;
class NiControllerManager;
class NiNode;
class NiPoint3;
class PackageTarget;
class PerkEntryVisitor;
class Projectile;
class QueuedFile;
class SpellItem;
class TESAmmo;
class TESBoundObject;
class TESForm;
class TESIdleForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;
class TESTopic;
class TESTopicInfo;
class TESWorldSpace;
class bhkCharacterController;
class bhkNPCollisionObject;
class bhkRagdollPenetrationUtil;
struct ActorInventoryEvent;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
struct ActorMovementData;
struct BGSBehaviorRootData;
struct BSTObjectArenaScrapAlloc;
struct CommandedActorData;
struct DetectionEvent;
struct EvaluateForAcquire_Results;
struct HighProcessData;
struct IDLE_REPLAY_DELAY;
struct IdleSelectionMovementData;
struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct ObjectEquipParams;
struct ObjectstoAcquire;
struct SubGraphData;
struct SubgraphHandle;
struct SubgraphIdentifier;
template <class T, class U, class V, template <class> class W> class BSResponse;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class AnimationStanceFireLocationData;
template <class T> class AnimationStanceNodeLocationData;
template <class T> class BGSObjectInstanceT;
template <class T> class BSPointerHandleSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class DoNothingUnhandledPolicy;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace AnimationSpeedInformationTypes { struct AnimationStateAdjustment; }
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace Movement { struct MaxSpeeds; struct TypeData; }
namespace MovementLargeDelta { struct IdleSelectionData; }

enum WEAPON_CULL_TYPE {
    WEAPON_CULL_GENERAL,
    WEAPON_CULL_ANIMATION,
    WEAPON_CULL_WEAPON_SWITCH,
};

enum class ArchetypePendingChangeType : unsigned char {
    None,
    Flavor,
    Archetype,
};

struct DetectionEvent {
    DetectionEvent() {
        iActionValue = 0;
        Location = NiPoint3::ZERO;
        fTimeStamp = -FLT_MAX;
        hRef = BSUntypedPointerHandle<>::hNull;
    }

    int iActionValue;  // 0x0
    NiPoint3 Location;  // 0x4
    AITimeStamp fTimeStamp;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x14
};

class EquippedItemData : public NiRefObject {
public:
    virtual void SaveGame(BGSSaveFormBuffer *, const EquippedItem &) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer *, const EquippedItem &) = 0;
    virtual unsigned int GetObjectType() const = 0;
};

class EquippedItem {
public:
    EquippedItem() : Item(0, 0), pEquipSlot(0), EquipIndex(UINT_MAX) {}
    EquippedItem(const BGSObjectInstance &arObject, const BGSEquipSlot *apEquipSlot, BGSEquipIndex aEquipIndex, EquippedItemData *apData)
        : Item(arObject), pEquipSlot(apEquipSlot), EquipIndex(aEquipIndex), spData(apData) {}
    const BGSObjectInstance & QItem() const { return Item; }
    const BGSEquipSlot * QEquipSlot() const { return pEquipSlot; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    EquippedItemData *QData() const { return spData; }
    bool QValid() const { return Item.QObject() != 0; }
    bool operator>(const EquippedItem &arItem) const { return EquipIndex.QIndex() > arItem.EquipIndex.QIndex(); }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BGSObjectInstance Item;  // 0x0
    const BGSEquipSlot * pEquipSlot;  // 0x10
    BGSEquipIndex EquipIndex;  // 0x18
    NiPointer<EquippedItemData> spData;  // 0x20
};

class EquippedWeaponData : public EquippedItemData {
public:
    EquippedWeaponData(Actor * apActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    EquippedWeaponData();
    virtual ~EquippedWeaponData();
    TESAmmo * QAmmo() const { return pAmmo; }
    unsigned int QAmmoCount() const { return uiAmmoCount; }
    AimModel * QAimModel() const { return pAimModel; }
    MuzzleFlash * QMuzzleFlash() const { return pMuzzleFlash; }
    NiAVObject * QFireNode() const { return pFireNode; }
    ATTACK_STATE_ENUM QAttackState() const { return eAttackState; }
    void SetAmmoCount(unsigned int auiCount) { uiAmmoCount = auiCount; }
    void SetFireNode(NiAVObject * apFireNode) { pFireNode = apFireNode; }
    void SetAttackState(ATTACK_STATE_ENUM aeAttackState) { eAttackState = aeAttackState; }
    const AnimationStanceFireLocationData<NiPoint3> * GetFireLocationData(unsigned int auiStanceKey) const;
    const BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator> & QFireLocationDataArray() const {
        return FireLocationArray;
    }
    void GenerateFireLocationData(const Actor & arActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    void ClearFireLocationData();
    void PreloadWeapon(Actor * apActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    void SetupFireSounds(const Actor & arFiringActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    void PlayFireSounds(const Actor & arFiringActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    void StopLoopingFireSounds();
    void ReleaseSounds(bool abImmediate);
    virtual void SaveGame(BGSSaveFormBuffer *, const EquippedItem &) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, const EquippedItem & arEquippedItem);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uitype = BSCRC32::CRC("EquippedWeaponData");
        return uitype;
    }
protected:
    void RefreshAttackHandle(const BGSSoundDescriptorForm & arDesc, float afDist, NiAVObject * apSoundNode, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    void RefreshReverbHandle(float afDist, NiAVObject * apSoundNode, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    void PlayAttackHandle();
    void PlayReverbHandle();
    NiAVObject * GetFireSoundNode(const Actor & arFiringActor);
    TESAmmo * pAmmo;  // 0x10
    unsigned int uiAmmoCount;  // 0x18
    AimModel * pAimModel;  // 0x20
    MuzzleFlash * pMuzzleFlash;  // 0x28
    NiAVObject * pFireNode;  // 0x30
    ATTACK_STATE_ENUM eAttackState;  // 0x38
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator> FireLocationArray;  // 0x40
    NiPointer<QueuedFile> spWeaponPreload;  // 0x58
    NiPointer<QueuedFile> spProjectilePreload;  // 0x60
    NiPointer<BSCloneReserver> spReserveProjectileClones;  // 0x68
    BSSoundHandle hIdleSound;  // 0x70
    BSSoundHandle hAttackSound;  // 0x78
    BSSoundHandle hReverbSound;  // 0x80
    BSSoundHandle hPrevAttack;  // 0x88
    BSSoundHandle hPrevReverb;  // 0x90
    const BGSSoundKeywordMapping * pAttackSoundData;  // 0x98
    bool bReverbSoundIsTail;  // 0xa0
};

class EquippedWeapon : public EquippedItem {
public:
    const BGSObjectInstanceT<TESObjectWEAP> &QWeapon() const { return static_cast<const BGSObjectInstanceT<TESObjectWEAP> &>(Item); }
    const EquippedWeaponData &QWeaponData() const { return *QData(); }
    EquippedWeaponData *QData() const { return static_cast<EquippedWeaponData *>(EquippedItem::QData()); }
};

namespace AIMHProcessDefs {

enum RequestedAnimationSet {
    RAS_DEFAULT,
    RAS_LOADING_DEFAULT,
    RAS_EQUIPPED_WEAPON,
    RAS_LOADING_WEAPON,
    RAS_SPECIAL_IDLE,
    RAS_CURRENT_INTERACTION_ANIM,
    RAS_LOADING_INTERACTION_ANIM,
    RAS_COUNT,
};

}  // namespace AIMHProcessDefs

enum ACQUIRE_TYPE {
    ACQUIRE_TYPE_NONE = -1,
    ACQUIRE_TYPE_ALREADY_HELD,
    ACQUIRE_TYPE_NOOWNED_GROUND,
    ACQUIRE_TYPE_NOOWNED_CONTAINER,
    ACQUIRE_TYPE_BUY_NPC,
    ACQUIRE_TYPE_STEALGROUND,
    ACQUIRE_TYPE_PICKPOCKET,
    ACQUIRE_TYPE_KILL,
    ACQUIRE_TYPE_COUNT,
};

class AIProcess {
public:
    enum FADE_STATE {
        FADE_NORMAL,
        FADE_IN,
        FADE_OUT,
        FADE_TELEPORT_IN,
        FADE_TELEPORT_OUT,
        FADE_OUT_DISABLE,
        FADE_OUT_DELETE,
        FADE_STATE_COUNT,
    };
    enum HEAD_TRACK_TYPE {
        HEAD_TRACK_TYPE_DEFAULT,
        HEAD_TRACK_TYPE_ACTION,
        HEAD_TRACK_TYPE_COMBAT,
        HEAD_TRACK_TYPE_DIALOG,
        HEAD_TRACK_TYPE_SCRIPT,
        HEAD_TRACK_TYPE_PROCEDURE,
        HEAD_TRACK_TYPE_COUNT,
    };
    class PendingActorHeadData : public BSFaceGenPendingHeadData {
    public:
        PendingActorHeadData(TESNPC * apNPC, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, bool abChargen, bool abUpdateBodyTint, unsigned short ausUpdateFlags);
        virtual ~PendingActorHeadData();
        virtual void PostProcess();
    private:
        virtual void DoOnTaskFinished();
        unsigned short usUpdateFlags;  // 0x88
    };
    AIProcess();
    ~AIProcess();
#ifdef BETAVERSION
    const char *GetDebugLastIdleEventPlayed() const;
    const char *GetDebugLastIdleFilePlayed() const;
    void Notify(const BSAnimationGraphEvent &arEvent);
    void RegisterGraphEventSink(BSTEventSink<BSAnimationGraphEvent> *apSink);
    void UnregisterGraphEventSink(BSTEventSink<BSAnimationGraphEvent> *apSink);
    BSTEventSource<BSAnimationGraphEvent> *GetGraphEventSource();
#endif
    void MoveToHigh(Actor &);
    void MoveToMiddleHigh();
    void MoveToMiddleLow();
    void MoveToLow();
    void Update(Actor * apActor, float afTimeDelta);
    void Update(Actor * apActor);
    void UpdateMissedPackages(Actor * apActor, bool abActionflag);
    bool VisitProcedureTree(Actor & arActor, ActorPackage & arActorPack, IVisitProcedures & arVisitor, float afSeconds, bool abEvaluateConditions, bool abPackageDone, bool abLoadIntoFurniture);
    void InitActorAnimPose(Actor * apActor);
    NiPoint3 GetCurrentPackageLocation(Actor * apActor);
    bool CheckforNewPackage(Actor * apActor, bool abFlag);
    float GetTimeDelta() const;
    void ComputeLastTimeProcessed();
    bool IsWandering() const;
    void SetLastTimeProcessed(float afTime, bool aAffectMovement);
    float GetLastTimeProcessed(bool aNegateTimeAdjustments) const {
        if (aNegateTimeAdjustments)
            return fHourLastProcessed - fTimeAdjustmentsMade;
        return fHourLastProcessed;
    }
    unsigned int GetLastDateProcessed() const { return iDateLastProcessed; }
    void SetLastDateProcessed(unsigned int aiDate) { iDateLastProcessed = aiDate; }
    int GetProcessedDay() const;
    int GetProcessedMonth() const;
    int GetProcessedYear() const;
    void SetPackageEvaluateHour(int aiHour);
    int GetPackageEvaluateHour() const;
    void SetActivateReady(bool abFlag);
    bool QActivateReady() const;
    BSTSmallArray<IDLE_REPLAY_DELAY, 1> * GetReplayDelayArray();
    bool FindSpecialIdletoPlay(Actor & arActor, DEFAULT_OBJECT aeDefaultAction, TESBoundObject * apObject, TESObjectREFR * apRef);
    bool SetupSpecialIdle(Actor & arActor, DEFAULT_OBJECT aeDefaultAction, TESIdleForm * apIdle, bool abTestConditions, TESObjectREFR * apTargetOverride);
    bool StopCurrentIdle(Actor & arActor, bool abInstant, bool abKillFlavor);
    void SetPickNewIdle(bool abNew);
    bool GetPickNewIdle() const;
    void ToggleDonotInterruptAnimation();
    bool GetDonotInterruptAnimation() const;
    bool IsQueueDialogueInterrupt() const;
    void QueueDialogueInterrupt(bool abQueued);
    void SetSkipVoiceEndIdleStop(bool abValue);
    bool GetSkipVoiceEndIdleStop() const;
    bool QRunningPackageIdle() const;
    void SetLastCrippledValue(const ActorValueInfo * apActorValue);
    const ActorValueInfo * GetLastCrippledValue() const;
    void SetReturnFaceTimer(float afDelay);
    float GetReturnFaceTimer();
    void UpdateHoldFaceTimer(Actor * apActor);
    void SetTryTalkTimer(float afDelay);
    float GetTryTalkTimer();
    void SetTryTalkAmount(unsigned short auiAmount);
    unsigned short GetTryTalkAmount();
    void SetLastSeenLocationFromTarget();
    void SetLastSeenLocation(const NiPoint3 & loc);
    const NiPoint3 * GetLastSeenLocation() const;
    MagicItem * GetCurrentPackageSpell();
    void SetCurrentPackageSpell(MagicItem * apSpell);
    void ClearFaceAnimationData();
    bool GetIdleDoneOnce() const;
    void SetIdleDoneOnce(bool abflag);
    bool ProcessActivateOneHour(Actor * apActor);
    bool IsDoingSayTo() const;
    void SetDoingSayTo(bool abFlag);
    void ProcessSandman(Actor * apActor);
    void CallVampireFeedAttack(Actor * apActor);
    void ProcessCannibal(Actor * apActor);
    void ClearFurniture(Actor & arActor, SIT_SLEEP_STATE aNewState);
    void ClearOccupiedFurniture(Actor & arActor, SIT_SLEEP_STATE aNewState);
    bool SetTargetForPackage(Actor * apActor);
    TESObjectREFR * SetLocationForPackage(Actor * apActor, bool abSecondLoc);
    TESObjectREFR * GetCurrentDestinationReference(Actor * apActor, bool abInterrupt);
    NiPoint3 GetCurrentDestinationCoordinate(Actor * apActor, bool abInterrupt);
    TESObjectCELL * GetCurrentDestinationCell(Actor * apActor);
    TESWorldSpace * GetCurrentDestinationWorldSpace(Actor * apActor);
    float GetCurrentDestinationRadius(Actor * apActor);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetDialogTarget() const;
    void ClearDialogTarget();
    const IAIWorldLocation * GetSandboxLocation() const;
    void SetSandboxLocation(const IAIWorldLocation * apLocation);
    bool GetIgnoringCombat() const;
    void SetIgnoringCombat(bool abIgnore);
    float GetSocialTalkTimer() const;
    void SetSocialTalkTimer(float afTime);
    void ProcessRemoveWorn(Actor * apActor, bool abInterateIndex);
    void CreateFollowforEscort(Actor * apActor, TESPackage * apEscort);
    bool GetDetectAlert() const;
    void SetDetectAlert(bool abflag);
    void SetFistsDrawn(bool abFistsDrawn);
    void RandomlyPlaySpecialIdles(Actor * apActor);
    void ResetSearchTimer();
    void ModEssentialDownTimer();
    float GetEssentialDownTimer() const;
    void SetEssentialDownTimer(float afvalue);
    void ResetSearchChatterTimer();
    DetectionEvent * GetActorsDetectionEvent();
    void SetActorsDetectionEvent(Actor *, const NiPoint3 &, int, TESObjectREFR *);
    void RemoveDetectionEvent();
    void CheckForExpiredDetectionEvent();
    bool GetPickpocketed() const;
    void SetPickpocketed(bool abPick);
    void ResetDelayTimer();
    void ResetTalkTimer();
    void SetCurrentActionComplete(bool abValue);
    bool GetCurrentActionComplete() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTarget();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetIdleTarget();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget();
    bool IsEscortingPlayer();
    void SetTarget(Actor * apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetIdleTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetFollowTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetEscortingPlayer(bool abVal);
    void SetTarget_MiddleHigh(Actor * apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ClearTarget();
    void ClearTarget_MiddleHigh();
    void SetUpdateEditorDeadActorModel(bool abVal);
    bool QUpdateEditorDeadActorModel() const;
    void SetEditorDeadActorActive(bool abVal);
    bool QEditorDeadActorActive() const;
    BSFaceGenAnimationData * GetFaceAnimationData(Actor & arActor);
    TESAmmo * GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const;
    void SetCurrentAmmo(BGSEquipIndex aEquipIndex, TESAmmo * apAmmo);
    void SetCurrentAmmoCount(BGSEquipIndex aEquipIndex, unsigned int auiCount);
    int GetNumberOfItemsActivated() const;
    void SetNumberOfItemsActivated(int aiNumber);
    void ResolveEquipmentQueue(Actor * apActor);
    void ForceEquipmentWornQueue(Actor * apActor);
    bool IsItemQueued() const;
    void AddQueuedItem(Actor * apActor, bool abEquip, TESBoundObject * apObject, ObjectEquipParams & arParams);
    void RemoveQueuedItem(TESBoundObject * apObject, unsigned int auiStackIndex);
    void RemoveAllQueuedItems();
    void StoreBonePointers(NiControllerManager *, NiNode *);
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> * GetBoneScaleMap(Actor & arActor, bool abRecreate, NiAVObject * apAlternate3D) const;
    NiNode * GetWeaponBone(const Actor & arActor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped, BGSEquipIndex aEquipIndex);
    NiNode * GetTorchBone(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped);
    NiNode * GetShieldBone(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped);
    NiNode * GetQuiverBone(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped);
    bool GetAnimationEventResponse(BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount> & arspAnimResponse) const;
    bool SetAnimationEventResponse(const BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount> & arspAnimResponse);
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr) const;
    bool SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgr);
    BSAnimationGraphVariableCache * GetVariableCache() const;
    void ClearDefaultAndWeaponAnimationSubGraphs(const Actor & arActor);
    bool AddSubGraphIdleManagerRoot(const BSFixedString & arBehaviorRoot, bool abForFirst, const SubgraphIdentifier & arIdentifier);
    bool ActivateSubGraphIdleManagerRoot(const Actor & arActor, const SubgraphIdentifier & arIdentifier);
    bool DeactivateSubGraphIdleManagerRoot(const Actor & arActor, const SubgraphIdentifier & arIdentifier);
    bool RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier & arIdentifier);
    void ClearActiveButUnusedSubGraphIdleManagerRoot();
    bool GetSubGraphIdleManagerRoots(bool abForFirst, BSScrapArray<BSFixedString> & arBehaviorRootA) const;
    bool GetSubGraphIdleManagerRoots(bool abForFirst, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arBehaviorRootA) const;
    bool GetSubGraphRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> & arBehaviorRootA, const bool abAllowReleasedRoots) const;
    bool GetActiveButReleasedRootData(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32> & arBehaviorRootA) const;
    bool GetLoadedButToBeReplacedRootData(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32> & arBehaviorRootA) const;
    bool ApplyLoadedButToBeReplacedRootData(const Actor & arActor, const BSAnimationGraphManager & arAnimationGraphManagerC, const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> & arSavedLoadedButToBeReplacedSubgraphDataA);
    void SetupSubgraphData(const Actor & arActor, const SubgraphIdentifier & arIdentifier);
    void GenerateStanceData(const Actor & arActor);
    bool GetStanceData(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> & arspStanceData) const;
    const AnimationStanceNodeLocationData<NiPoint3> * GetNodeLocationData(unsigned int auiStanceKey) const;
    const BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> * GetNodeLocationDataArray() const;
    float GetStanceHeight(const ActorStance & arStance) const;
    float GetHeadHeightOffset() const;
    bool GetQueuedModifyInitialAnimationPose() const;
    void ClearQueuedModifyInitialAnimationPose() const;
    bool GetAvoidPlayer() const;
    void SetAvoidPlayer(bool abValue) const;
    void ClearSubGraphs(const Actor & arActorC, const bool abKeepingGraphManagerC);
    void SetPreloadedInitialSubgraphs(const Actor & arActorC, ExtraAnimGraphPreload & arPreloadExtra);
    void SetPreloadedFurnitureSubgraph(const Actor & arActorC, ExtraAnimGraphPreload & arPreloadExtra);
    bool GetLockedLocation() const;
    void SetLockedLocation(bool abValue);
    bool GetIsAggressor() const;
    void SetIsAggressor(bool abFlag);
    bool LoadInitialSubGraphs(const Actor & arActorC, const BSAnimationGraphManager & arAnimationGraphManagerC);
    bool LoadSubGraphsForLoadGame(Actor & arActor, const BSAnimationGraphManager & arAnimationGraphManagerC);
    bool AreInitialSubGraphsLoaded(const Actor & arActor, const IO_TASK_PRIORITY aePriority) const;
    bool LoadInstantInteractionAnimations(Actor & arActor);
    bool PerformInstantInteractionAnimationIfQueued(Actor & arActor, bool abAlwaysPerform);
    bool IsInstantInteractionInProgress() const;
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor & arActor) const;
    bool IsDefaultSubgraphFinishedLoading(const Actor & arActor) const;
    bool RequestLoadAnimationsForDefaultChange(Actor & arActor);
    void ClearUnusedDefaultAnimationSet(const Actor & arActor);
    bool HasDefaultAnimationSet() const;
    bool CurrentlyLoadingDefaultSet() const;
    bool IsWeaponSubgraphFinishedLoading(const Actor & arActor) const;
    bool RequestLoadAnimationsForWeaponChange(Actor & arActor);
    void ClearUnusedWeaponAnimationSet(const Actor & arActor);
    bool CurrentlyLoadingWeaponSet() const;
    SubgraphIdentifier GetWeaponSubgraphID() const;
    bool QueueItemEquip();
    bool IsItemEquipQueued() const;
    void ClearItemEquipQueued();
    void SetProcessingForceEquip(const bool abProcessingC);
    bool IsProcessingForceEquip() const;
    bool IsDoingCommand() const;
    void SetDoingCommand(bool bDoingCommand);
    bool IsPCapLineFired() const;
    void SetPCapLineFired(bool abLineFired);
    bool IsPlayingPCap() const;
    void SetPlayingPCap(bool abPlaying);
    bool IsPCapLineFailed() const;
    void SetPCapLineFailed(bool abFailed);
    void LoadFurnitureSubGraph(const Actor & arActor, TESObjectREFR & arFurniture, bool abResetFurnitureAnimPlayed);
    void SwapFurnitureSubGraphs();
    void ReleaseFurnitureSubGraphs(const Actor & arActor, bool aReleaseLoading, bool aReleaseCurrent);
    void QueueAnimationAction(const DEFAULT_OBJECT & arAction);
    void QueueAnimationGraphAdjustments(const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arAdjustmentAC);
    void GetLastQueuedAnimationGraphAdjustments(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arAdjustmentsA);
    void RunQueuedAnimationActionAndAdjustments(Actor & arActor);
    void ForceWeaponDrawnSheathed(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped, Actor * apActor, BIPED_OBJECT aeBipedObjectWeapon);
    void SetItemBeingUsed(TESBoundObject * apobject);
    void CreateFollownoEscort(Actor * apActor, bool abflag, bool abForce);
    float GetAwarePlayerTimer() const;
    void ModAwarePlayerTimer(float afTimer);
    void SetAwarePlayerTimer(float afTimer);
    float GetHelloTimer() const;
    void ModHelloTimer(float afTimer);
    void SetHelloTimer(float afTimer);
    void SetCombatDelayTimer(float afvalue);
    bool CheckCombatDelayTimer() const;
    bool ComputeCanInitiateDialogueWithNPC(Actor * apActor, Actor * apTalkToActor, bool abMustDetect) const;
    bool ComputeCanRespondToDialogueFromNPC(Actor *, Actor *);
    void RemoveSpokenToActor(Actor * apActor);
    void AddSpokenToActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    bool IsSpokenListEmpty() const;
    void ClearSpokenList();
    bool IsActorInSpokenList(Actor * apActor) const;
    float GetLastSpokenToTimer() const;
    void SetLastSpokenToTimer(float aFloat);
    bool IsActorInsideAmbushArea(Actor * apActor, Actor * apTarget);
    bool CheckIfThereSomeoneTalkWith(Actor * apActor);
    void SendRandomDialogue(Actor * apActor);
    TESPackage * GetRunOncePackage();
    const TESPackage * GetRunOncePackage() const;
    void SetRunOncePackage(TESPackage * apPack, Actor * apActor);
    void ClearRunOncePackage(Actor & arActor);
    void SetRunOnceProcedureIndex(int aiNewIndex);
    int GetRunOnceProcedureIndex() const;
    void AddToRunOnceProcedureIndex(int aiOffset);
    void ClearGreetingInfoData();
    bool IsPackageDone(Actor *) const;
    ActorPackage & GetActorPackage() { return CurrentPackage; }
    const ActorPackage & GetActorPackage() const;
    const TESPackage * GetCurrentPackage() const { return CurrentPackage.GetTESPackage(); }
    TESPackage * GetCurrentPackage() { return const_cast<TESPackage *>(CurrentPackage.GetTESPackage()); }
    void SetCurrentPackage(TESPackage * apNewPackage, Actor * apMob);
    void ClearCurrentPackage(Actor & arActor);
    void SetCurrentProcedureIndex(int aiNewIndex);
    int GetCurrentProcedureIndex() const;
    void AddToCurrentProcedureIndex(int aiOffset);
    void SetupNewPackage();
    const BSFixedStringCS & GetSubtitleItem() const;
    void SetSubtitleItem(const BSFixedStringCS & arSubtitleItem);
    void ClearSubtitleItem();
    void AddAvoidPathingArea(Actor * apActor, const NiPoint3 & aPoint, float afRadius, float afTimeToExpire, TESObjectREFR * apRef);
    bool IsAvoidAreaInAvoidPathingList(const TESObjectREFR * apRef) const;
    void SetAvoidWaitTimer(float aftime);
    void RemoveAvoidPathingNode(const TESObjectREFR * apRef);
    float GetHeadTrackChangeTimer() const;
    void SetHeadTrackChangeTimer(float afTimer);
    float GetActivationHeight() const;
    void SetActivationHeight(float afHeight);
    TESBoundObject * GetItemBeingUsed() { return pItemBeingUsed; }
    void ClearLastHeadTrackTarget();
    ActorPackage * GetEditorActorPackage() {
        if (CurrentPackage.GetTESPackage())
            return &CurrentPackage;
        return 0;
    }
    ActorPackageData * GetCurrentPackageInstanceData() { return CurrentPackage.GetInstanceData(); }
    ActorPackageData * GetRunOncePackageInstanceData();
    ActorPackageData * GetInstanceDataThatIsRunning();
    ActorPackage * GetActorPackageThatIsRunning();
    TESPackage * GetPackageThatIsRunning();
    const TESPackage * GetPackageThatIsRunning() const;
    int GetProcedureIndexRunning() const;
    void SetProcedureIndexRunning(int ainumb);
    void AddToProcedureIndexRunning(Actor * apActor, int ainumb);
    PROCEDURE GetProcedureThatIsRunning() const;
    bhkCharacterController * GetCharController();
    void SetCharController(NiPointer<bhkCharacterController> apControl);
    void SetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> & arRagdollPen);
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> & arRagdollPen) const;
    void EndMoveMessage(Actor *) {}
    void ProcessFollow(Actor * apActor, bool abFlag, int aeMovemode, bool abPursuit);
    void ProcessPursue(Actor * apActor, int aeMoveMode);
    void ProcessFlee(Actor * apActor);
    bool ProcessGreet(Actor * apActor, TESTopic * apGreetTopic, TESTopicInfo * apGreetTopicInfo, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
    bool ProcessGreet(Actor * apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR * apTarget, BGSDialogueBranch * apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
    void CleanUpGreetingInfo();
    void QueueDeathDialogue(Actor * apActor);
    void ClearDeathDialogue();
    void QueueDialogueToSay(Actor * apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESTopic * apTopic, TESObjectREFR * apTarget);
    void PlayQueuedGreeting(Actor * apActor);
    void ClearQueueofGreetings();
    bool GetGreetingsQueued() const;
    DialogueItem * GetGreetingInfo();
    void SkipRestofGreeting();
    bool GetSkippingRestofGreeting() const;
    void ProcessObserveCombat(Actor * apActor);
    void SetCommandState(bool abFlag, bool abWorkshopMode, Actor * apActor);
    bool GetCommandState() const;
    bool GetCommandWorkShopState() const;
    TESPackage * GetCommandPackage() const;
    void SetCommandPackage(TESPackage * apPack);
    COMMAND_TYPE QCommandType();
    void SetCommandType(COMMAND_TYPE aeType);
    bool QBlockPackageEvalForCompanionCommand(Actor & arActor);
    TESForm * GetCurrentRetrieveTarget() const;
    void SetCurrentRetrieveTarget(TESForm * apTarget, Actor * apActor);
    void SetQueuedDialogueTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void ProcessGetUpOneHour(Actor * apActor);
    bool SitOrSleep(Actor & arActor);
    void AlignToFurnitureAndAddPostAnimSitSleep(Actor & arActor);
    bool ShouldDisableCharController(const TESObjectREFR * apFurnitureRef, unsigned int aiFurnitureNum) const;
    bool ProcessGetUp(Actor * apActor);
    void ProcessTravel(Actor * apActor, bool abNewpackage, bool abIterateindex, int aeMoveMode, bool abSecondLoc);
    bool QTalkingtoPC() const;
    void SetTalkingtoPC(bool abTalking);
    int GetEmotionsDisposition(Actor *, TESObjectREFR *) const { return 0; }
    void SetBreathTimer(float afTimer);
    float GetBreathTimer() const;
    bool GetGreetingFlag() const;
    void SetGreetingFlag(bool abFlag);
    float GetSoundDelay() const;
    void SetSoundDelay(float afDelay);
    void AddDynamicIdleCRCImpl(unsigned int auiCRC);
    void GetPreviousDynamicIdleCRCSImpl(unsigned int * CRCA, unsigned int auiRequestSize) const;
    bool GetAlert() const;
    void SetAlert(bool abFlag);
    bool GetPackageIdleDone() const;
    void ClearAcquireList();
    void SetIdleTimer(float aftime);
    void ResetPackageIdleTimer();
    bool EnterCombat(Actor * apActor, Actor * apTarget, Actor * apAlly);
    void StartCombatFleePackage(Actor * apActor, Actor * apTarget);
    void CallforHelp(Actor * apActor, Crime * apCrime);
    void CallforHelpQueued(Actor * apActor, Crime * apCrime);
    void SetStaggerDirection(float afStaggerDirection);
    float GetStaggerDirection() const;
    void SetStaggerMagnitude(float afStaggerMagnitude);
    float GetStaggerMagnitude() const;
    int CalculateMoveMode(Actor * apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);
    void SetActorsAnimation(Actor * apActor, int emovemode, bool abCheckAlwaysRun);
    void SetEvalTimer(float afTime);
    void DelayPackAndProcEval(float afMinTime);
    float GetProcedureEvalTimer() const;
    void SetProcedureEvalTimer(float afTime);
    void FinishDying(Actor * apActor);
    bool IsRunningRunOnce() const;
    bool IsAFollower() const;
    void SetFollower(bool abFlag);
    bool GetWaitingForVoice() const;
    bool GetWaitingforLipFile() const;
    bool GetLipQueued() const;
    bool GetLipFileFailed() const;
    const LipSynchAnim * GetLipAnim() const;
    const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > & GetLipAnimHandle() const;
    void SetLipAnim(const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > & arhLipSynchAnim);
    void ClearLipAnim(Actor * apActor);
    void SetPlantedExplosive(bool abFlag);
    bool GetPlantedExplosive() const;
    TESIdleForm * GetLastIdlePlayed();
    void SetLastIdlePlayed(TESIdleForm * apIdle);
    bool QAggroRadiusStarted() const;
    void SetAggroRadiusStarted(bool abFlag);
    BGSSoundOutput * GetSoundOutPutModel() const;
    void SetSoundOutPutModel(BGSSoundOutput * apModel);
    ActiveEffectList * GetActiveEffectList();
    bool GetIsDualCasting() const;
    void SetDualCasting(bool abVal);
    const NiPoint3 & GetLocationOffsetByWaterLevel(const Actor & arActor);
    float GetDesiredSpeed() const;
    void SetDesiredSpeed(const float afSpeedC);
    float GetAnimationSpeed() const;
    void SetAnimationSpeed(const float afSpeedC);
    const NiPoint3 & GetMovementRotation() const;
    float GetDirection() const;
    void SetDirection(const float afDirectionC);
    float GetPitch() const;
    void SetPitch(const float afPitchC);
    float GetRoll() const;
    void SetRoll(const float afRollC);
    float GetHeadingRotationSpeed() const;
    void SetHeadingRotationSpeed(const float afRotationSpeedC);
    float GetPitchRotationSpeed() const;
    void SetPitchRotationSpeed(const float afRotationSpeedC);
    float GetRollRotationSpeed() const;
    void SetRollRotationSpeed(const float afRotationSpeedC);
    void SetLookAt(Actor * apActor, const NiPoint3 & arTarget);
    bool GetLookAt() const;
    const NiPoint3 & GetLookAtLocation() const;
    void DisableLookAt(Actor & arActor);
    void SetHeadTrackPathingFaceTarget(Actor & arActor, const NiPoint3 & arTarget);
    void ClearHeadTrackFaceTarget(Actor & arActor);
    bool IsHeadTrackPathingToFaceTarget() const;
    void SetEating(bool abEating);
    bool GetEating() const;
    void SetFleeing(bool abFleeing);
    bool GetFleeing() const;
    bool GetAutomaticFireAtLeastOnce() const;
    void SetAutomaticFireAtLeastOnce(bool abVal);
    bool CanForceGreet(Actor * apActor) const;
    void KnockParalyze(Actor & arActor);
    void KnockExplosion(Actor * apActor, const NiPoint3 & aSourceLocation, float afMagnitude);
    void UpdateKnockState(Actor & arActor);
    void ClearKnockState(Actor & arActor, const bool aQueryMobilityForKnockState);
    void GetUpFromKnock(Actor & arActor);
    unsigned char GetTracerCounter() const;
    void SetTracerCounter(unsigned char aucCounter);
    void SaveWeaponLastPos(BGSEquipIndex aEquipIndex, const NiPoint3 & aPos);
    const NiPoint3 & GetWeaponLastPos(BGSEquipIndex aEquipIndex) const;
    void QueueBodyPartData(const Actor & arActor, IO_TASK_PRIORITY aePriority);
    void Update3dModel(Actor * apActor, bool abQueueUpdate);
    void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
    void Clear3DUpdateFlag(RESET_3D_FLAGS aeFlag);
    void ClearAll3DUpdateFlags();
    bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    unsigned short GetAll3DUpdateFlags() const;
    void ClearObjectFromAcquireList(TESObjectREFR * aID);
    void ClearObjectFromAcquireList(unsigned int aID);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLastGreeted() const;
    void SetLastGreeted(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    const BSSoundHandle & GetSoundHandle(ACTOR_SOUND_HANDLE aeType) const;
    void SetSoundHandle(ACTOR_SOUND_HANDLE aeType, const BSSoundHandle & aSound);
    void StopSoundHandle(ACTOR_SOUND_HANDLE aeType);
    void StartTorchSound(Actor * apActor);
    bool GetMovementStopped() const;
    void ClearMovementStopped();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDoorActivated() const;
    void SetDoorActivated(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahDoor, bool abWithoutAnimation);
    bool ActivateLastDoor(Actor * apActor);
    void SetDetectionModifier(float afvalue);
    float GetDetectionModifier() const;
    void ForceDetectionUpdate();
    float GetGreetingTimer() const;
    void SetGreetingTimer(float afTimer);
    void SetSpeakingTopic(TESTopic * apTopic);
    TESTopic * GetSpeakingTopic() const;
    TESTopicInfo * GetLastGreeting() const;
    void SetLastGreeting(TESTopicInfo * apInfo);
    TESTopicInfo * GetNextGreeting() const;
    void SetNextGreeting(TESTopicInfo * apInfo);
    float GetExclusiveTimer() const;
    void SetExclusiveTimer(float afTimer);
    float GetDyingTimer() const;
    void SetDyingTimer(float afTimer);
    bool IsTalking(Actor * apActor);
    void SetSitSleepState(Actor * apActor, SIT_SLEEP_STATE aeState);
    const TESIdleForm * GetFurnitureIdle() const;
    void SetFurnitureIdle(const TESIdleForm * apFurnitureIdle);
    unsigned int GetFurnitureMarkerID() const;
    unsigned int GetOccupiedFurnitureMarkerID() const;
    void SetFurnitureMarkerID(unsigned int aiId);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentFurniture() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOccupiedFurniture() const;
    bool GetIsFurnitureForSleeping(bool bCheckOccupied) const;
    bool GetIsFurnitureForSitting(bool bCheckOccupied) const;
    void SetStartedFurnitureAnimation() const;
    bool HasStartedFurnitureAnimation() const;
    const NiPoint3 & GetFurnitureEntryPosition() const;
    void SetFurnitureEntryPosition(const NiPoint3 & arPoint);
    float GetFurnitureEntryAngle() const;
    void SetFurnitureEntryAngle(float afAngle);
    float GetFurnitureEntryFootstepDeltaTarget() const;
    void SetFurnitureEntryFootstepDeltaTarget(const float afNewTimeTargetC);
    bool GetFurnitureSubgraphID(SubgraphIdentifier & arFurnitureSubgraphID) const;
    void SetFurnitureSubgraphID(const SubgraphIdentifier & arNewSubgraphID);
    unsigned int GetFurnitureIndex() const;
    void SetFurnitureIndex(unsigned int aiIndex);
    bool GetFurnitureEntryLeftFootFirst() const;
    void SetFurnitureEntryLeftFootFirst(bool bLeftFootFirst);
    void SetCurrentFurnitureToOccupied();
    void CalculateAndStoreWalkingFurnitureEntryInfo(float afLeftFootAnimTime, float afRightFootTime);
    bool CalculateFurnitureEntryPointandAnimation(Actor & arActor, bool abPreferStandingEnters);
    bool IsInCombatFurniture() const;
    void SetPlayerBed(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahBed);
    bool GetHostileGuard() const;
    void SetHostileGuard(bool abHostileGuard);
    const NiPoint3 & GetActorMountEntryPosition() const;
    bool CalculateMountPosition(Actor & arRider, Actor & arMount, float fXOffset, float fYOffset, float fZOffset);
    bool ContinuingPackageforPC() const;
    void SetContinuingPackage(bool abContinuing);
    void SetHorseMountEntryPosition(const NiPoint3 & arPoint);
    void MoveRider(Actor * apActor);
    bool IsTargetActivated() const;
    void SetTargetActivated(bool abFlag);
    bool HasBeenAttacked() const;
    void SetBeenAttacked(bool abFlag);
    float QTorchEvalTimer() const;
    void ModTorchEvalTimer();
    void SetTorchEvalTimer(float afTime);
    void SetSleepingTimer(float afTime);
    void UpdateSleepTimer(Actor * apActor);
    BSLightingShaderProperty * GetLightingShaderProperty();
    void SetLightingShaderProperty(BSLightingShaderProperty * apProp);
    void CalculateLightValue(Actor * apActor, bool abIgnoreTorch);
    float CalculateDynamicLightValue() const;
    AITimeStamp GetLightLevelTimeStamp() const;
    void SetLightLevelTimeStamp(AITimeStamp aTime);
    void SetShouldCalculateLight();
    void ComputeShouldUseTorch(Actor * apActor);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetGenericLocation() const;
    void SetGenericLocation(TESObjectREFR * apLoc);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetSecondGenericLocation() const;
    void SetSecondGenericLocation(TESObjectREFR * apLoc);
    void ClearCurrentDataforProcess(Actor * apActor);
    void SetCommandingActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCommandingActor, Actor * apProcessOwner, ActiveEffect * apCommandEffect);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
    void InvalidateCommandedActorEffect(ActiveEffect * apCommandEffect);
    void SetLastBoundWeapon(TESObjectWEAP * apBoundWeapon);
    TESObjectWEAP * GetLastBoundWeapon();
    void SetPackageEndTimerValue(float afTime);
    float GetPackageEndTimerValue() const;
    bool GetStartedConversation() const;
    void SetStartedConversation(bool abStart);
    void SetFurniture(Actor & arActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(Actor & arActor, BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGameFurniture(Actor * pactor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spFurniture, unsigned int iMarkerID);
    void SetBeginIdlesPlayed(bool abFlag);
    bool GetBeginIdlesPlayed() const;
    void SetEndIdlesPlayed(bool abFlag);
    bool GetEndIdlesPlayed() const;
    void StartNewPackage(Actor * apActor, TESPackage * apPack);
    void ChangePackage(Actor * apActor, TESPackage * apPack);
    void PackageDone(Actor * apActor, TESPackage * apPack);
    float GetSceneHeadTrackTimer() const;
    void SetSceneHeadTrackTimer(float afTime);
    float GetPCapVoiceFailsafeTimer() const;
    void SetPCapVoiceFailsafeTimer(float afTime);
    void CalculateIgnoreCombatState(Actor * apActor, TESPackage * apPack);
    bool IsPackageDoneOnce() const;
    void SetPackageDoneOnce(bool abFlag);
    float GetAlphaMult() const;
    void SetAlphaMult(float afAlpha);
    float GetScriptRefractionPower() const;
    void SetScriptRefractionPower(float afRefractPower);
    int GetNumberGuardsArresting() const;
    void ModNumberGuardsArresting(int ivalue);
    void SetNumberGuardsArresting(int ivalue);
    bool ShouldCheckFlare(ActiveEffectList * apList, MagicSystem::FlareType aeFlareType);
    void SetRefreshFlareFlags();
    void ProcessGuardWarn(Actor * apActor, Actor * apWarnActor);
    BSSimpleList<SpellItem *> * GetLeveledSpells(Actor * apActor, bool abIncludeDiseases);
    void SetForceNextUpdate(bool abForce);
    bool GetForceNextUpdate() const;
    void SetArrested(bool abFlag);
    bool GetArrested() const;
    void RespondToSmallBump(Actor * apActor, Actor * apBumper);
    void SetBumped(BUMP_TYPE aeFlag);
    BUMP_TYPE GetBumped() const;
    void FillBumpTimer();
    void ClearBumpTimer();
    void NotifyGuardAboutActivation(Actor * apActor, TESObjectREFR * apActionRef, TESObjectREFR * apActivated, bool abOldStyleGuardPackage);
    AIProcess::FADE_STATE GetFadeState() const;
    bool DoesFadeProhibitAction() const;
    void FadeIn(Actor *, bool);
    void FadeOut(Actor *, TESObjectREFR *, bool);
    void FadeAndDisable(Actor * apActor);
    void FadeAndDelete(Actor * apActor);
    bool FadeUpdate(Actor * apActor, float afFadeDuration);
    float GetFadeAlpha() const;
    void SkipFadeIn(Actor * apActor);
    void ForceFadeToNormal(Actor * apActor);
    float GetElevatorFadeTimer();
    void SetElevatorFadeTimer(float afTime);
    void SetDefaultHeadTrackTarget(Actor * apForActor, TESObjectREFR * apRef);
    void SetActionHeadTrackTarget(Actor * apForActor, TESObjectREFR * apRef);
    void SetScriptHeadTrackTarget(Actor * apForActor, TESObjectREFR * apRef);
    void SetCombatHeadTrackTarget(Actor * apForActor, TESObjectREFR * apRef);
    void SetDialogHeadTrackTarget(Actor * apForActor, TESObjectREFR * apRef);
    void SetProcedureHeadTrackTarget(Actor * apForActor, TESObjectREFR * apRef);
    void ClearDefaultHeadTrackTarget(Actor * apForActor);
    void ClearActionHeadTrackTarget(Actor * apForActor, bool abHoldDefault);
    void ClearScriptHeadTrackTarget(Actor * apForActor);
    void ClearCombatHeadTrackTarget(Actor * apForActor);
    void ClearDialogHeadTrackTarget(Actor * apForActor, bool abHoldDefault);
    void ClearProcedureHeadTrackTarget(Actor * apForActor, bool abHoldDefault);
    void ResetEyeTracking(Actor * apForActor);
    const NiPoint3 & GetHeadTrackOffset() const;
    float GetHeadTrackOffsetTimer() const;
    void SetHeadTrackOffsetTimer(float afTime);
    void ModDetectionModifierTimer();
    float GetDetectionModifierTimer() const;
    void ClearAllHeadTrackTargets(Actor * apForActor);
    void RemoveHeadTrackTarget(Actor * apForActor, TESObjectREFR * apRef);
    bool CanSetDefaultHeadTrackTarget() const;
    bool CanSetActionHeadTrackTarget() const;
    bool CanSetCombatHeadTrackTarget() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentHeadTrackTarget(AIProcess::HEAD_TRACK_TYPE aType) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentHeadTrackTarget() const;
    AIProcess::HEAD_TRACK_TYPE GetCurrentHeadTrackType() const;
    const char * GetCurrentHeadTrackTypeString() const;
    bool GetForceRotate() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLastHeadTrackTarget() const;
    void SetIsSummonedCreature(bool abValue);
    bool GetIsSummonedCreature() const;
    float GetDeathTime() const;
    void SetDeathTime(float afDeathTime);
    AITimeStamp GetDeathTimeStamp() const;
    float GetDeathForce() const;
    void SetDeathForce(float afDeathForce);
    void ClearDeathForce();
    const NiPoint3 & GetDeathForceDirection() const;
    void SetDeathForceDirection(const NiPoint3 & arDirection);
    bool GetAllowDeathForce() const;
    void SetAllowDeathForce(bool abAllowDeathForce);
    MuzzleFlash * CreateMuzzleFlash(Projectile * apProjectile, TESObjectREFR * apParentRef);
    MuzzleFlash * GetCurrentMuzzleFlash(BGSEquipIndex aEquipIndex);
    void ClearMuzzleFlash(BGSEquipIndex aEquipIndex);
    void ClearMuzzleFlashes();
    AimModel * GetAimModel(BGSEquipIndex aEquipIndex) const;
    void StoreNodes(NiNode * apNode, BGSBodyPartData * apBodyPartData);
    void StoreDismemberedLimbNode(BGSBodyPartDefs::LIMB_ENUM aeLimb, NiNode * apNode);
    NiNode * GetDamageNode(BGSBodyPartDefs::LIMB_ENUM aeIndex) const;
    NiAVObject * GetHeadNode();
    NiAVObject * GetTorsoNode();
    NiAVObject * GetFaceTargetSourceNode() const;
    void TryReserveProjectileClones();
    short GetAnimActionSuccess() const;
    void SavePackageToExtraData(Actor * apMob);
    void LoadPackageFromExtraData(Actor * apMob);
    TESIdleForm * GetCurrentProcessIdle() const;
    void SetCurrentProcessIdle(TESIdleForm * apIdle);
    ArchetypePendingChangeType GetArchetypeChangeType() const;
    void SetArchetypeChangeType(const ArchetypePendingChangeType & aeAnimArchetypeChangeTypeC);
    void ClearArchetypeChangeType() { SetArchetypeChangeType(ArchetypePendingChangeType()); }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentProcessIdleTarget() const;
    void SetCurrentProcessIdleTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ModTrackedDamage(Actor * apAggressor, float afAmount);
    float QTrackedDamage() const { return fTrackedDamage; }
    float GetActorLightLevel() const;
    void SetActorLightLevel(float aflight);
    void DeferHideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiNode * apDismemberedLimbRoot, NiNode * apReplacementLimb, bool abExplosion);
    void UpdateDeferredHideDismemberedLimbs(Actor * apActor, float afDeltaTime);
    void SetCreatureLipSynchAnim(LipSynchAnim *);
    LipSynchAnim * GetCreatureLipSynchAnim();
    void SetCreatureLipSynchStartTime(unsigned int);
    unsigned int GetCreatureLipSynchStartTime() const;
    HitData * GetLastHitData();
    void SetLastHitData(const HitData & arData);
    void ClearLastHitData();
    BSFaceGenNiNode * GetFaceSkinnedNode();
    void SetFaceSkinnedNode(BSFaceGenNiNode * apNode);
    void CheckCachedValueFlags(Actor * apActor);
    void OpenEyes(Actor & arActor);
    void CloseEyes(Actor & arActor);
    void CloseEyesInstantly(Actor & arActor);
    bool TransitionToExpression(Actor & arActor, const BSFixedString & arExpression);
    const BSFixedString & GetCurrentEmotionalExpression(Actor & arActor);
    void SetFacesLipSynchResourceAndSoundHandle(Actor & arActor, BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > & arhAnim, BSSoundHandle ahSound);
    void ResetFaceData(Actor & arActor, float afOverTime);
    bool DidFaceChangeLastUpdate(Actor & arActor);
    bool QFaceGenLoadPending() const;
    static void SetFaceGenLoadPending(void * apData);
    static void ClearFaceGenLoadPending(void * apData);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetPathLookAtTarget() const;
    void SetPathLookAtTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ClearPathLookTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    ActorKnowledge * GetActorKnowledge(Actor * apTarget) const;
    ActorKnowledge * CreateActorKnowledge(Actor * apOwner, Actor * apTarget);
    void UpdateDetection(Actor * apOwner, Actor * apTarget);
    void UpdateDetection(Actor * apOwner);
    void ClearDetection();
    bool AimAtTarget(Actor * apActor, TESObjectREFR * apTarget, bool abHighArc, float afAngleTolerance, ACTOR_LOS_LOCATION aeAimLocation);
    bool GetReactedToDeadBody(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > pHandle) const;
    void AddActorToDeadBodyArray(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > pHandle);
    bhkNPCollisionObject * GetPoseBound() const;
    static void ReleaseDefaultPoseBoundShape();
    void RefreshClothExtraDataCache(const Actor & arActor);
    void ClearClothExtraDataCache(const Actor & arActor);
    const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> * GetClothExtraDataCache(const Actor & arActor) const;
    CachedValues * QCachedValues() const { return pCachedValues; }
    bool HasCachedValues() const { return pCachedValues != 0; }
    void ClearCachedActorValues();
    void SetCachedValueDirty(CachedValues::Flags aeWhich) {
        if (pCachedValues)
            pCachedValues->iFlags &= ~aeWhich;
    }
    bool IsCachedValueFlagSet(CachedValues::Flags aeWhich) const {
        if (pCachedValues)
            return (pCachedValues->iFlags & aeWhich) != 0;
        return pCachedValues != 0;
    }
    void SetCachedValueFlag(CachedValues::Flags aeWhich, bool abSet) {
        if (pCachedValues) {
            if (abSet)
                pCachedValues->iFlags |= aeWhich;
            else
                pCachedValues->iFlags &= ~aeWhich;
        }
    }
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem & arItem) const;
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot * apSlot) const;
    void GetItemsInSlot(const BGSEquipSlot * apSlot, BSScrapArray<EquippedItem> & arReturnArray) const;
    void SetEquippedItem(Actor * apActor, const BGSObjectInstance & arItem, const BGSEquipSlot * apSlot);
    void ClearEquippedItem(Actor * apActor, TESForm * apItem, const BGSEquipSlot * apSlot);
    void ClearEquippedItems(Actor * apActor);
    void NotifyItemEquipped(Actor * apActor, const EquippedItem & arEquippedItem);
    void NotifyItemUnequipped(Actor *, const EquippedItem &);
    void GetEquippedItems(BSScrapArray<EquippedItem> &arEquippedItemArray) const {
        BSAutoLock<BSSpinLock> equippedArrayLock(GetEquippedItemArrayLock());
        const BSTArray<EquippedItem> *parray = GetEquippedItemArray();
        if (parray)
            parray->CopyTo(arEquippedItemArray);
    }

    unsigned int GetEquippedItems(unsigned char aeFormType, BSScrapArray<EquippedItem> &arEquippedItemArray) const {
        ForEachEquippedItem(aeFormType, [&](const EquippedItem &arItem) -> BSContainer::ForEachResult {
            arEquippedItemArray.Add(arItem);
            return BSContainer::Continue;
        });
        return arEquippedItemArray.QSize();
    }

    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon &arWeapon) const {
        if (GetEquippedItem(aEquipIndex, arWeapon) && arWeapon.QItem()->GetFormType() == WEAP_ID)
            return true;
        static_cast<EquippedItem &>(arWeapon) = EquippedItem();
        return false;
    }

    unsigned int GetEquippedWeapons(BSScrapArray<EquippedWeapon> &arEquippedWeaponArray) const {
        ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            arEquippedWeaponArray.Add(arWeapon);
            return BSContainer::Continue;
        });
        return arEquippedWeaponArray.QSize();
    }

    bool GetEquippedItemData(BGSEquipIndex, NiPointer<EquippedItemData> &) const;
    bool GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData> &aspData) const {
        EquippedItem item;
        EquippedWeaponData *ptmp = 0;
        if (GetEquippedItem(aEquipIndex, item) && item.QData() && item.QData()->GetObjectType() == EquippedWeaponData::GetClassType())
            ptmp = static_cast<EquippedWeaponData *>(item.QData());
        aspData = ptmp;
        return aspData != 0;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachEquippedItem(Functor &arFunctor) const {
        BSAutoLock<BSSpinLock> equippedArrayLock(GetEquippedItemArrayLock());
        const BSTArray<EquippedItem> *parray = GetEquippedItemArray();
        return parray ? parray->ForEach(arFunctor) : BSContainer::Continue;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachEquippedItem(const Functor &arFunctor) const {
        BSAutoLock<BSSpinLock> equippedArrayLock(GetEquippedItemArrayLock());
        const BSTArray<EquippedItem> *parray = GetEquippedItemArray();
        return parray ? parray->ForEach(arFunctor) : BSContainer::Continue;
    }

    // Only the items whose form is of the given type
    template <class Functor>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Functor &arFunctor) const {
        BSAutoLock<BSSpinLock> equippedArrayLock(GetEquippedItemArrayLock());
        const BSTArray<EquippedItem> *parray = GetEquippedItemArray();
        return parray ? parray->ForEach([&](const EquippedItem &arItem) -> BSContainer::ForEachResult {
            return arItem.QItem()->GetFormType() == aeFormType ? arFunctor(arItem) : BSContainer::Continue;
        })
                      : BSContainer::Continue;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachEquippedWeapon(const Functor &arFunctor) const {
        return ForEachEquippedItem(WEAP_ID, [&](const EquippedItem &arItem) -> BSContainer::ForEachResult {
            return arFunctor(static_cast<const EquippedWeapon &>(arItem));
        });
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachAimModel(const Functor &arFunctor) const {
        return ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            AimModel *paimModel = arWeapon.QWeaponData().QAimModel();
            return paimModel ? arFunctor(paimModel) : BSContainer::Continue;
        });
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachMuzzleFlash(const Functor &arFunctor) const {
        return ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            MuzzleFlash *pmuzzleFlash = arWeapon.QWeaponData().QMuzzleFlash();
            return pmuzzleFlash ? arFunctor(pmuzzleFlash) : BSContainer::Continue;
        });
    }

    void SetWeaponIdleSound(BGSEquipIndex aEquipIndex, const BSSoundHandle & ahSound);
    void GetWeaponIdleSound(BGSEquipIndex aEquipIndex, BSSoundHandle & arhResult) const;
    void SetupFireSounds(const Actor & arFiringActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex) const;
    void PlayFireSounds(const Actor & arFiringActor, BGSEquipIndex aEquipIndex) const;
    bool StartShout(TESShout * apShout, TESShout::VariationID aeVariation);
    void FinishCurrentShout(bool abSuccess, const char * apErrorMessage);
    VOICE_STATE GetCurrentVoiceState() const;
    void SetCurrentVoiceState(VOICE_STATE aeState);
    TESShout * GetCurrentShout() const;
    TESShout::VariationID GetCurrentShoutVariation() const;
    void SetCurrentShoutVariation(TESShout::VariationID aeVariation);
    float GetVoiceTimeElapsed() const;
    void SetVoiceTimeElapsed(float afTime);
    float GetVoiceRecoveryTime() const;
    void SetVoiceRecoveryTime(float afDelay);
    float GetRegenDelay(const ActorValueInfo & arInfo) const;
    void UpdateRegenDelay(const ActorValueInfo & arInfo, float afValue);
    void SetRegenDelay(const ActorValueInfo & arInfo, float afValue);
    void SetStopShoutAudioManually(bool abVal);
    bool GetStopShoutAudioManually() const;
    bool GetAlwaysHit() const;
    void SetAlwaysHit(bool abAlwaysHit);
    bool GetDoNoDamage() const;
    void SetDoNoDamage(bool abDoNoDamage);
    bool GetPreventCombat() const;
    void SetPreventCombat(bool abPreventCombat);
    void SetFaceAnimationData(BSFaceGenAnimationData * apAnimData);
    bool ShouldWaitForEscortTarget(Actor *, Actor *, BSPathingLocation &, float, float, bool *, bool *, float *, float *);
    const NiPointer<BGSAttackData> & GetAttackData();
    bool FindAttackData(Actor * apActor, const BSFixedString & arAttackEvent, NiPointer<BGSAttackData> & arspAttackData);
    void ClearAttackData();
    bool QAllowForceReadyWeapon() const;
    void SetAllowForceReadyWeapon(bool abFlag);
    bool QProcedureDoesEquip() const;
    void SetProcedureDoesEquip(bool abFlag);
    float GetBleedoutRate() const;
    void SetBleedoutRate(float afRate);
    float GetBleedoutTimer() const;
    void SetBleedoutTimer(float afTimer);
    float GetBleedoutMaxHealth() const;
    void SetBleedoutMaxHealth(float afValue);
    void SetBleedoutAttacker(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahAttacker);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetBleedoutAttacker() const;
    bool GetDyingFromBleedout() const;
    void SetDyingFromBleedout(bool abValue);
    bool GetKillQueued() const;
    void SetKillQueued(bool abValue);
    bool GetRagdollInstant() const;
    void SetRagdollInstant(bool abValue);
    void SetWardState(MagicSystem::WardState aeState);
    MagicSystem::WardState GetWardState() const;
    float GetMaxWardPower() const;
    void SetMaxWardPower(float afVal);
    bool GetDialogueQueueEmpty() const;
    void UpdatePassByCameraEffects(Actor * apActor);
    PLAYER_ACTION GetPlayerActionReactionType() const;
    void SetPlayerActionReactionType(PLAYER_ACTION aeAction);
    static const char * GetVoiceStateText(VOICE_STATE aeState);
    bool ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData & arData, float afDelta, ActorMotionFeedbackOutput & arRetData);
    void SetLastBumpDirection(float afDirection);
    float GetLastBumpDirection() const;
    static unsigned __int64 QExtraArrow3DUpdateInterval() { return 1000; }
    unsigned __int64 GetNextExtraArrow3DUpdate() const;
    void SetNextExtraArrow3DUpdate(unsigned __int64 auiNext);
    void HandleExtraArrow3DUpdate(Actor * apActor, bool abFade);
    unsigned char GetPerkRank(Actor * apActor, const BGSPerk * apPerk);
    void AddPerkEntry(BGSPerkEntry * apPerkEntry);
    void RemovePerkEntry(BGSPerkEntry * apPerkEntry);
    bool HasPerkEntries(unsigned char acEntryPoint) const;
    void ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor & arVisitor);
    void ApplyPerksFromBase(Actor * apOwner);
    void ClearPerks();
    void NotifyInventoryEvent(const ActorInventoryEvent & arEvent);
    void RegisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent> * apSink);
    void UnregisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent> * apSink);
    void TrapSoul();
    bool GetSoulTrapped() const;
    void QueueUpdateMovmentTypeCache(bool abShouldQueue);
    bool ShouldPerformQueuedMovmentTypeCache() const;
    bool GetCachedMovementType(Movement::TypeData & arOutMovementType) const;
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds & arOutSpeeds) const;
    void SetCrimeReaction(Crime * apCrime);
    Crime * GetCrimeReaction();
    void StartDeferredKill(bool abFromScript);
    void AddDeferredKill(Actor & arActor);
    void EndDeferredKill(bool abFromScript, Actor & arActor);
    bool IsDeferredKill() const;
    void ResetDeferredKillStatus();
    bool IsScriptDeferredKill() const;
    void StartKillMoveTimer();
    void StartStaggerTimer();
    void StartMountDismountTimer();
    void ClearMountDismountTimer();
    void StartRangeWaypointIdleTimer();
    void ClearRangeWaypointIdleTimer();
    float GetRangeWaypointIdleTimeRemaining() const;
    bool CheckRangeWaypointIdleTimer() const;
    bool GetFreezeGraphLocomotionChannel() const;
    void FreezeGraphLocomotionChannel(bool abFreeze);
    bool GetFreezeGraphLocomotionEvents() const;
    void FreezeGraphLocomotionEvents(bool abFreeze);
    void GetLastGraphMotionVariables(bool & arbIsAllowingRotation, bool & arbIsGraphDriven) const;
    void SetLastGraphMotionVariables(const bool abIsAllowingRotation, const bool abIsGraphDriven);
    float GetAbsorbTimer() const;
    void SetAbsorbTimer(float afValue);
    bool GetEndAlarm() const;
    void SetEndAlarm(bool abFlag);
    void SetFaceGenGeomHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > & arhFaceGenGeomHandle);
    unsigned int QEventID() const;
    void SetEventID(unsigned int aiID);
    void SetDialogueTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor);
    void InvalidateReanimateData();
    Actor * GetReanimateCaster() const;
    MagicItem * GetReanimateSpell() const;
    void SetReanimateData(Actor * apCaster, MagicItem * apSpell);
    void ProcessGuard(Actor * apActor);
    bool CanProcessPackage(Actor * apActor, TESPackage * apPackage) const;
    static float QCurrentGameHour() { return fCurrentGameHour; }
    static CALENDAR_MONTH QCurrentGameMonth() { return eCurrentGameMonth; }
    static char QCurrentGameDay() { return cCurrentGameDay; }
    static unsigned int QCurrentGameYear() { return iCurrentGameYear; }
    static unsigned int GetPackedDate();
    static void SetCurrentGameHour(float afHour) { fCurrentGameHour = afHour; }
    static void SetCurrentGameMonth(CALENDAR_MONTH aeMonth) { eCurrentGameMonth = aeMonth; }
    static void SetCurrentGameDay(char acDay) { cCurrentGameDay = acDay; }
    static void SetCurrentGameYear(unsigned int auiYear) { iCurrentGameYear = auiYear; }
    void ClearNodes();
    void SaveCharController(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadCharController(BGSLoadFormBuffer * apLoadGameBuffer);
    char GetLastTurn() const;
    void SetLastTurn(char acLastTurn);
    void SetFarGeometry(bool abFlags);
    bool QFarGeometry() const;
    float GetActorHeight() const;
    void SetActorHeight(float afHeight);
    bool GetAnimationGraphDelta(NiPoint3 & arAnimDelta, float & arfTimeDelta) const;
    void SetAnimationGraphDelta(const NiPoint3 & arAnimDelta, float afTimeDelta);
    float QAnimationHeadingMod() const;
    void SetAnimationHeadingMod(float afAnimationHeadingMod);
    float QAnimationPitchMod() const;
    void SetAnimationPitchMod(float afAnimationPitchMod);
    float QAnimationRollMod() const;
    void SetAnimationRollMod(float afAnimationRollMod);
    const NiPoint3 & QAnimationGraphAngleMod() const;
    void SetAnimationGraphAngleMod(const NiPoint3 & arAnimAngleMod);
    void EndBumpTimer();
    void ResetBumpTimer();
    void SetCachedMovementType(const Movement::TypeData & arMovementType);
    void SetVoiceTimer(float afTime);
    float GetVoiceTimer() const;
    void SetHitReactionTimer(float afTime);
    float GetHitReactionTimer() const;
    bool GetSkippedLastUpdate() const;
    void SetSkippedLastUpdate(bool abVal);
    void QueuePlayerActivation(bool abForceGreet, TESTopicInfo * apTopicInfo);
    bool QPlayerActivationQueued() const;
    BGSAnimationSequencer * GetAnimationSequencer();
    void PlayTorchUnequip(Actor & arActor, TESBoundObject * apObject);
    void SetMaxAlpha(float afAlpha);
    float QMaxAlpha() const;
    bool GetPlayerActivated();
    void SetPlayerActivated(bool abActivate);
    void SetDesiredPathingData(const IdleSelectionMovementData & arIdleSelectionData);
    void SetDesiredPathingDataFromMovementController(const Actor & arActor);
    void ClearDesiredPathingData();
    const NiPoint3 & QPathingCurrentMovementSpeed() const;
    const NiPoint3 & QPathingCurrentRotationSpeed() const;
    const NiPoint3 & QPathingDesiredPosition() const;
    const NiPoint3 & QPathingDesiredOrientation() const;
    const NiPoint3 & QPathingDesiredMovementSpeed() const;
    const NiPoint3 & QPathingDesiredRotationSpeed() const;
    bool QPathingIdleSelectionEnums(MovementLargeDelta::IdleSelectionData & arOutIdleEnums) const;
    bool GetPathingRequestedQuickTurn() const;
    bool GetCachedPathingLocation(const Actor & arActor, BSPathingLocation & arPathingLocation);
    void ClearCachedPathingLocation();
    template <class Functor>
    void ForEachActorKnowledge(Functor &arFunctor) {
        if (pHigh) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> knowledgeLock(QKnowledgeLock());
            QKnowledgeArray().ForEach([&](const BSTTuple<unsigned int, NiPointer<ActorKnowledge> > &arPair) -> BSContainer::ForEachResult {
                return arFunctor(arPair.First, arPair.Second);
            });
        }
    }

    template <class Functor>
    void ForEachActorKnowledge(const Functor &arFunctor) {
        if (pHigh) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> knowledgeLock(QKnowledgeLock());
            QKnowledgeArray().ForEach([&](const BSTTuple<unsigned int, NiPointer<ActorKnowledge> > &arPair) -> BSContainer::ForEachResult {
                return arFunctor(arPair.First, arPair.Second);
            });
        }
    }

    PROCESS_TYPE GetProcessLevelType() const { return static_cast<PROCESS_TYPE>(ucProcessLevel); }
    void UpdateTimers(Actor & arActor, float afDelta);
    bool GetApproachingAutoTeleportDoor() const;
    void SetApproachingAutoTeleportDoor(bool abApproachingAutoTeleportDoor);
    bool GetMovementOutputData(ActorMovementData & arOutOutputData) const;
    void SetMovementOutputData(const ActorMovementData & arOutputData);
    void NotifyGunStateChanged();
    void GetCurrentEquipmentArray(const Actor * apActor, BSScrapArray<const IKeywordFormBase *> & arEquipmentArray) const;
    TESIdleForm * GetTalkIdle() const;
    void SetTalkIdle(TESIdleForm * apIdle);
    bool GetActorEyeLocation(const Actor * apActor, NiPoint3 & arEyeLocation) const;
    void SetEyeTrackingState(bool abEnable, Actor * apActor);
    unsigned int QEyeTrackingHandle() const;
    void PlayVoiceFile(DialogueResponse * apResponse, Actor * apActor, BGSSoundOutput * apOutputModel, bool abPCapcall);
    void UpdateGunState(Actor & arActor);
    bool SetWeaponBonesCulled(const Actor & arActor, bool aCullStateToSet, WEAPON_CULL_TYPE aeWeaponCullType);
    bool UpdateWeaponCullState(const Actor & arActor);
    void ResetCullWeapons();
    bool GetShouldWeaponsBeCulled() const;
    bool QAnimWeaponCulled() const;
    unsigned char QCodeWeaponCulled() const;
    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor & arActor, TESPackage & arPackage, TESObjectREFR * apTarget);
    static bool ForceMountToLand(Actor & arMount);
    void SetupCharacterControllerForSitSleep(Actor & arActor, TESObjectREFR * apFurniture, unsigned int aiFurnitureID);
    void ResetTarget(Actor * apActor);
    void SetIdleChatterTimer(float afTimer);
    float GetIdleChatterTimer() const;
    void SetInitializingPosition(bool aInitializingPosition) { InitializingPosition = aInitializingPosition; }
    bool QInitializingPosition() const { return InitializingPosition; }
    void SetupAnimationForSitSleep(Actor & arActor, TESObjectREFR * apFurniture);
private:
    BSSpinLock * GetEquippedItemArrayLock() const;
    const BSTArray<EquippedItem, BSTArrayHeapAllocator> * GetEquippedItemArray() const;
    void GetTargetForPackage(Actor * apActor, TESPackage * apPackage, NiPointer<TESObjectREFR> & aspTarget);
    TESObjectREFR * GetLocationForPackage(Actor * apActor, TESPackage * apPackage, bool abSecondLoc);
    void SetPackageIdleDone(bool abFlag);
    void SetAnimationActiveFlag(bool abflag);
    bool SetupPathFinding(Actor * apActor, const NiPoint3 & aDestPoint, TESObjectCELL * apDestIntCell, TESWorldSpace * apDestWorld);
    void SetAnimActionSuccess(short aivalue);
    void SortObjectListByType();
    void SortObjectListByDistance();
    void EvaluateOrderAcquireList_High(EvaluateForAcquire_Results & arResults);
    void EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results & arResults);
    void BuildMultiTargetObjectList(Actor * apActor, TESObjectREFR * pref, PACKAGE_OBJECT_TYPE eType);
    void AddCommandedActor(CommandedActorData & arCommandedActorData, Actor * apProcessOwner);
    void RemoveCommandedActor(CommandedActorData & arCommandedActorData);
    void DispelCommandedActor(CommandedActorData & arCommandedActorData);
    bool SetCurrentPackageFromSchedule(Actor * apActor);
    TESObjectREFR * SetTargetData(Actor * apActor, TESPackage * apPackage, PackageTarget * ptarg);
    void ProcessNotify(Actor * apActor);
    void UpdateAnimGraphEventTimeout(Actor & arActor, float afDeltaTime);
    void FindBedChairs(Actor * apActor, bool abSit, TESObjectREFR * apRefLoc);
    void ReactToCrime(Actor * apActor);
    void CheckForGreetingIdleChatter(Actor * apActor);
    void SetDefaultSubgraph(const Actor & arActorC, BSTSmallArray<SubgraphHandle, 2> & arNewDefaultSubgraphHandle, BSTSmallArray<SubgraphIdentifier, 2> & arNewDefaultSubgraphID);
    void SetFurnitureSubgraph(const Actor & arActorC, BSTSmallArray<SubgraphHandle, 2> & arNewFurnitureSubgraphHandle);
    void SetWeaponSubgraph(const Actor & arActorC, BSTSmallArray<SubgraphHandle, 2> & arNewWeaponSubgraphHandle, BSTSmallArray<SubgraphIdentifier, 2> & arNewWeaponSubgraphID);
    bool CullWeapons(WEAPON_CULL_TYPE aWeaponCullType);
    bool UncullWeapons(WEAPON_CULL_TYPE aWeaponCullType);
    void PickPackageIdles(Actor * apActor);
    void ComputeIsAggroRadiusViolated(Actor * apActor);
    BSReadWriteLock & QKnowledgeLock();
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator> & QKnowledgeArray();
    void StartDeferredKillTimer();
    void UpdateDeferredKillTimer(Actor & arActor, float afDelta);
    void UpdateKillMoveTimer(Actor & arActor, float afDelta);
    void UpdateStaggerTimer(Actor & arActor, float afDelta);
    void UpdateMountDismountTimer(Actor & arActor, float afDelta);
    void UpdateHitReactionTimer(float afDelta);
    void UpdateHigh(Actor * apActor, float afTimeDelta);
    void UpdateHigh(Actor * apActor);
    void UpdateMiddleHigh(Actor * apActor, float afTimeDelta);
    void UpdateMiddleHigh(Actor * apActor);
    void UpdateMiddleLow(Actor * apActor);
    void UpdateLow(Actor * apActor);
    void ProcessFollow_High(Actor * apActor, bool abflag, int aemovemode, bool abPursuit);
    void ProcessFollow_MiddleHigh(Actor * apActor, bool abflag, int emovemode);
    void ProcessFollow_Low(Actor * apActor);
    bool ProcessFollowOneHour_MiddleHigh(Actor * apActor, bool abInterateIndex);
    bool ProcessFollowOneHour_High(Actor * apActor, bool abInterateIndex);
    void ProcessPursue_MiddleHigh(Actor * apActor, int emovemode);
    void ProcessPursue_Low(Actor * apActor, int emovemode);
    void ProcessFlee_MiddleHigh(Actor * apActor);
    void ProcessFlee_High(Actor * apActor);
    bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool, bool);
    void ProcessResponse(DialogueItem * apVoice, Actor * apActor, Actor * apTarget);
    void ProcessTravel_MiddleHigh(Actor * apActor, bool abNewpackage, bool abInterateindex, int aemovemode);
    void ProcessTravel_High(Actor * apActor, bool abNewpackage, bool abInterateindex, int aemovemode, bool abSecondLoc);
    bool EnterCombat_MiddleHigh(Actor * apActor, Actor * apTarget, Actor * apAlly);
    bool EnterCombat_Low(Actor * apActor, Actor * apTarget, Actor * apAlly);
    bool CheckforNewPackage_High(Actor * apActor, bool abFlag);
    bool CheckforNewPackage_MiddleHigh(Actor * apActor, bool abFlag);
    bool CheckforNewPackage_Priv(Actor * apActor, bool abFlag);
    void ProcessFleeNonCombat_High(Actor * apActor);
    void ProcessFleeNonCombat_MiddleHigh(Actor * apActor);
    void ProcessFleeNonCombat_Low(Actor * apActor);
    void ProcessLand_Low(Actor * apActor);
    void ProcessLand_High(Actor * apActor);
    bool ProcessActivate_High(Actor * apActor, bool abInterateindex);
    bool ProcessActivate_MiddleHigh(Actor * apActor, bool abInterateindex);
    bool ProcessActivate_Low(Actor * apActor, bool abInterateindex);
    bool ProcessUseItem_Low_Generic(Actor * apActor);
    bool ProcessUseItemAt_High(Actor * apActor);
    void ProcessAcquire_Low(Actor * apActor);
    void ProcessAcquire_MiddleHigh(Actor * apActor);
    void ProcessAlarm_Low(Actor * apActor);
    void ProcessAlarm_MiddleHigh(Actor * apActor);
    void ProcessAlarm_High(Actor * apActor);
    void ProcessMovementBlocked(Actor * apActor);
    void ProcessAmbushWait_High(Actor * apActor);
    void ProcessAmbushWait_Low(Actor * apActor);
    void ProcessCustom(Actor * apActor, bool abNewPackage, bool abPackageDone, float afSeconds);
    void ProcessEscort_Low(Actor * apActor);
    void ProcessEscort_MiddleHigh(Actor * apActor);
    bool ProcessEscortOneHour_MiddleHigh(Actor * apActor);
    bool ProcessEscortOneHour_High(Actor * apActor);
    void ProcessAvoidArea_Low(Actor * apActor);
    void ProcessEat_MiddleHigh(Actor & arActor);
    void ProcessEat_High(Actor * apActor, TESObjectREFR * apLocRef);
    bool ProcessEatOneHour_MiddleHigh(Actor * apActor);
    bool ProcessEatOneHour_High(Actor * apActor);
    void ProcessBuyObject_MiddleHigh(Actor * apActor);
    void ProcessBuyObject_High(Actor * apActor);
    void ProcessDialogue_MiddleHigh(Actor * apActor);
    bool ProcessDialogueActivate_MiddleHigh(Actor * apActor);
    bool ProcessDialogueActivate_High(Actor * apActor);
    bool CheckIfHasObject_LowOrMiddleHigh(Actor * apActor, int ainumb);
    bool CheckIfHasObject_High(Actor * apActor, int ainumb);
    bool ProcessUseFurniture_MiddleHigh(Actor * apActor, TESObjectREFR * apFurniture);
    void ProcessSurface_High(Actor * apActor);
    void ProcessSurfaceOneHour_High(Actor * apActor);
    void ProcessClearMountPosition_High(Actor * apActor);
    void ProcessClearPowerArmorExit_High(Actor * apActor);
    void ProcessAvoidArea_High(Actor * apActor);
    void ProcessBumpReaction_High(Actor * apActor);
    void ProcessGreetDead_High(Actor * apActor);
    void ProcessGuardStartTravelToLocation(Actor * apActor, GuardActorPackageData * apData);
    void ProcessGuardInit(Actor * apActor, GuardActorPackageData * apData);
    void ProcessGuardWaitToAttack(Actor * apActor, GuardActorPackageData * apData);
    void ProcessUseIdleMarker_High(Actor * apActor, TESObjectREFR * apRef);
    void ProcessMountHorse_High(Actor * apActor, TESObjectREFR * apTarget);
    void ProcessDismountHorse_High(Actor * apActor);
    void ProcessAcquire_High(Actor * apActor);
    void ProcessAccompany_High(Actor * apActor);
    void ProcessTakeBackItem_High(Actor * apActor);
    void ProcessWarning_High(Actor * apActor);
    void ProcessCreateFollow_High(Actor * apActor);
    void ProcessWander_High(Actor * apActor, const NiPoint3 * apCenter, float afRadius);
    bool ProcessWanderOneHour_High(Actor * apActor);
    void ProcessSleep_High(Actor * apActor);
    bool ProcessSleepOneHour_High(Actor * apActor);
    void ProcessPickPocket_High(Actor * apActor);
    void ProcessKill_High(Actor * apActor);
    void ProcessSteal_High(Actor * apActor);
    bool ShouldPickPackIdle(Actor * apActor);
    void CleanUpAfterProcessUseWeapon(Actor * apActor);
    void ClearData();
    BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> * AccessClothExtraDataCache(const Actor & arActor) const;
    void DoKnockExplosion(Actor * apActor, const NiPoint3 & aSourceLocation, float afMagnitude);
    void DoUpdate3dModel(Actor * apActor, unsigned short ausUpdateFlags);
    static float fCurrentGameHour;
    static CALENDAR_MONTH eCurrentGameMonth;
    static char cCurrentGameDay;
    static unsigned int iCurrentGameYear;
    MiddleLowProcessData * pMiddleLow;  // 0x0
    MiddleHighProcessData * pMiddleHigh;  // 0x8
    HighProcessData * pHigh;  // 0x10
    ActorPackage CurrentPackage;  // 0x18
    float fHourLastProcessed;  // 0x48
    float fTimeAdjustmentsMade;  // 0x4c
    unsigned int iDateLastProcessed;  // 0x50
    CachedValues * pCachedValues;  // 0x58
    int iNumberItemsActivate;  // 0x60
    BSSimpleList<ObjectstoAcquire *> ObjectList;  // 0x68
    BSSimpleList<TESObjectREFR *> GenericLocationsList;  // 0x78
    ObjectstoAcquire * pAcquireObject;  // 0x88
    ObjectstoAcquire * pSavedAcquireObject;  // 0x90
    float fEssentialDownTimer;  // 0x98
    float fDeathTime;  // 0x9c
    float fTrackedDamage;  // 0xa0
    TESBoundObject * pItemBeingUsed;  // 0xa8
    AITimer fCombatDelayTimer;  // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;  // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;  // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation;  // 0xc4
    BGSListForm * pTargetFormList;  // 0xc8
    unsigned int CurrentSpeakingTopicID;  // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation;  // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;  // 0xd8
    short sFormListNumb;  // 0xdc
    unsigned char ucLowProcessFlags;  // 0xde
    unsigned char ucProcessLevel;  // 0xdf
    bool bSkippedTimeStampForPathing;  // 0xe0
    bool bIgnoringCombat;  // 0xe1
    bool bEndAlarmOnActor;  // 0xe2
    bool bEscortingPlayer;  // 0xe3
    bool bUpdateEditorDeadModel;  // 0xe4
    bool bEditorDeadActive;  // 0xe5
    bool InitializingPosition;  // 0xe6
};
