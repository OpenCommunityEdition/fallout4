#pragma once
#include "shared/misc/handlemanager.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/iomanagerdef.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class Actor;
class ActorCause;
class ActorPackageData;
class AddCellGrassTask;
class AlchemyItem;
class BGSAcousticSpace;
class BGSDecalGroup;
class BGSEncounterZone;
class BGSGodRays;
class BGSKeyword;
class BGSLightingTemplate;
class BGSLoadFormBuffer;
class BGSLoadGameSubBuffer;
class BGSLocalizedString;
class BGSLocation;
class BGSLocationRefType;
class BGSMaterialSwap;
class BGSMessage;
class BGSMusicType;
class BGSObjectInstanceExtra;
class BGSOutfit;
class BGSPrimitive;
class BGSProjectile;
class BGSRefAlias;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundCategory;
class BGSSoundOutput;
class BGSVoiceType;
class BSAnimationGraphManager;
class BSExtraData;
class BSFixedString;
class BSInputEnableLayer;
class BSMultiBound;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;
class BSSoundHandle;
class BSSpinLock;
class BSTArrayHeapAllocator;
class BaseExtraList;
class BipedAnim;
class CellHfCollision;
class CollisionData;
class Crime;
class DialogueItem;
class DoorTeleportData;
class EnchantmentItem;
class ExtraActorCause;
class ExtraAliasInstanceArray;
class ExtraAnimGraphManager;
class ExtraBiped;
class ExtraCanTalkToPlayer;
class ExtraDataList;
class ExtraDismemberedLimbs;
class ExtraFactionChanges;
class ExtraFollower;
class ExtraFollowerSwimBreadcrumbs;
class ExtraLeveledItem;
class ExtraLight;
class ExtraLock;
class ExtraMapMarker;
class ExtraMissingRefIDs;
class ExtraNavMeshPortal;
class ExtraOutfitItem;
class ExtraPoison;
class ExtraRangedDistOverride;
class ExtraRefractionProperty;
class ExtraSayToTopicInfo;
class ExtraSayTopicInfoOnceADay;
class ExtraStartingPosition;
class ExtraTeleport;
class ExtraTextDisplayData;
class IDebugText;
class IKeywordFormBase;
class MapMarkerData;
class MultiBoundMarkerData;
class NiAVObject;
class NiNode;
class NiPoint3;
class NiTransform;
class OcclusionPlaneLinkedRefData;
class PatrolRefData;
class PortalLinkedRefData;
class QueuedFile;
class RagDollData;
class RefrInteraction;
class RoomRefData;
class SayOnceTopicInfos;
class SeenData;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESCombatStyle;
class TESFaction;
class TESFile;
class TESForm;
class TESGlobal;
class TESImageSpace;
class TESLevItem;
class TESModel;
class TESNPC;
class TESObject;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectREFR;
class TESPackage;
class TESQuest;
class TESRace;
class TESRegion;
class TESRegionList;
class TESTopic;
class TESTopicInfo;
class TESWaterForm;
class TESWorldSpace;
class TrespassPackage;
class bhkWorld;
struct BGSAwakeSoundData;
struct BSTObjectArenaScrapAlloc;
struct CellGrassData;
struct ExtraLightDataStruct;
struct FILE_POS_ROT;
struct RADIO_DATA;
struct REFR_LIGHT;
struct REFR_LOCK;
struct REF_ACTIVATE_DATA;
struct SubGraphData;
struct SubgraphHandle;
struct WORLD_LOCATION;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSWaterCollisionManager { class BGSWaterUpdateI; }
namespace BSCurrent { class ActionArray; }
namespace TESObjectREFRDef { class IAliasFunctor; class ILinkedReferenceFunctor; }

enum EXTRA_DATA_TYPE {
    EXTRA_NONE,
    EXTRA_HAVOK,
    EXTRA_CELL3D,
    EXTRA_WATERTYPE,
    EXTRA_REGIONLIST,
    EXTRA_SEENDATA,
    EXTRA_EDITOR_ID,
    EXTRA_CELLMUSICTYPE,
    EXTRA_SKYREGION,
    EXTRA_CELL_MID_LOW_PROCESS,
    EXTRA_CELLDETACHTIME,
    EXTRA_PERSISTENT_CELL,
    EXTRA_KEYWORDS,
    EXTRA_ACTION,
    EXTRA_STARTINGPOSITION,
    EXTRA_ANIM,
    EXTRA_HAVOKANIM,
    EXTRA_BIPED,
    EXTRA_USEDMARKERS,
    EXTRA_DISTANTDATA,
    EXTRA_RAGDOLLDATA,
    EXTRA_CELL_PREVISREFS,
    EXTRA_INITACTIONS,
    EXTRA_ESSENTIAL_PROTECTED,
    EXTRA_PACKAGESTARTLOC,
    EXTRA_PACKAGE,
    EXTRA_TRESPASS_PACKAGE,
    EXTRA_RUN_ONCE_PACKAGES,
    EXTRA_REFERENCE_HANDLE,
    EXTRA_FOLLOWER,
    EXTRA_LEVCREA_MOD,
    EXTRA_GHOST,
    EXTRA_ORIGINAL_REFERENCE,
    EXTRA_OWNERSHIP,
    EXTRA_GLOBAL,
    EXTRA_RANK,
    EXTRA_COUNT,
    EXTRA_HEALTH,
    EXTRA_RANGEDISTOVERRIDE,
    EXTRA_TIMELEFT,
    EXTRA_CHARGE,
    EXTRA_LIGHT,
    EXTRA_LOCK,
    EXTRA_TELEPORT,
    EXTRA_MAPMARKER,
    EXTRA_LEVELEDCREATURE,
    EXTRA_LEVELITEM,
    EXTRA_SCALE,
    EXTRA_SEED,
    EXTRA_MAGICCASTER,
    EXTRA_MAGICTARGET,
    EXTRA_MASTERFILECELL,
    EXTRA_PLAYERCRIMELIST,
    EXTRA_OBJECTINSTANCE,
    EXTRA_ENABLESTATEPARENT,
    EXTRA_ENABLESTATECHILDREN,
    EXTRA_ITEMDROPPER,
    EXTRA_DROPPEDITEMLIST,
    EXTRA_TELEPORTMARKER,
    EXTRA_UNUSED_WAS_INACTIVE_POWER_ARMOR,
    EXTRA_SAVED_HAVOK_DATA,
    EXTRA_CANNOTWEAR,
    EXTRA_POISON,
    EXTRA_MAGIC_LIGHT,
    EXTRA_LASTFINISHEDSEQUENCE,
    EXTRA_SAVED_ANIMATION,
    EXTRA_NORTHROTATION,
    EXTRA_SPAWNCONT,
    EXTRA_FRIEND_HITS,
    EXTRA_HEAD_TRACK_TARGET,
    EXTRA_BOUND_ARMOR,
    EXTRA_REFRACTION_PROPERTY,
    EXTRA_STARTINGWORLDORCELL,
    EXTRA_FAVORITE,
    EXTRA_EDITOR_REF3D_DATA,
    EXTRA_EDITOR_REFMOVE_DATA,
    EXTRA_INFO_GENERAL_TOPIC,
    EXTRA_NO_RUMORS,
    EXTRA_SOUND,
    EXTRA_TERMINALSTATE,
    EXTRA_LINKED_REF,
    EXTRA_LINKED_REF_CHILDREN,
    EXTRA_ACTIVATE_REF,
    EXTRA_ACTIVATE_REF_CHILDREN,
    EXTRA_TALK_TO_PLAYER,
    EXTRA_OBJECT_HEALTH,
    EXTRA_IMAGESPACE,
    EXTRA_NAVMESH_PORTAL,
    EXTRA_MODEL_SWAP,
    EXTRA_RADIUS,
    EXTRA_RADIATION,
    EXTRA_FACTION_CHANGES,
    EXTRA_DISMEMBERED_LIMBS,
    EXTRA_ACTOR_CAUSE,
    EXTRA_MULTIBOUND,
    EXTRA_MULTIBOUND_DATA,
    EXTRA_MULTIBOUND_REF,
    EXTRA_REFLECTED_REFS,
    EXTRA_REFLECTOR_REFS,
    EXTRA_EMITTANCE_SOURCE,
    EXTRA_RADIO_DATA,
    EXTRA_COMBAT_STYLE,
    EXTRA_LINK_COLOR_PAIR,
    EXTRA_PRIMITIVE,
    EXTRA_OPENCLOSEACTIVATE_REF,
    EXTRA_ANIMNOTE_RECEIVER,
    EXTRA_AMMO,
    EXTRA_PATROL_REF_DATA,
    EXTRA_PACKAGE_DATA,
    EXTRA_OCCLUSION_SHAPE,
    EXTRA_COLLISION_DATA,
    EXTRA_SAY_ONCE_A_DAY_TOPIC_INFO,
    EXTRA_ENCOUNTERZONE,
    EXTRA_SAY_TO_TOPIC_INFO,
    EXTRA_OCCLUSION_PLANE_REF_DATA,
    EXTRA_PORTAL_REF_DATA,
    EXTRA_PORTAL,
    EXTRA_ROOM,
    EXTRA_GOD_RAYS,
    EXTRA_ROOM_REF_DATA,
    EXTRA_GUARDED_REF_DATA,
    EXTRA_CREATURE_AWAKE_SOUND,
    EXTRA_WATER_ZONE_MAP,
    EXTRA_HORSE,
    EXTRA_IGNORED_BY_SANDBOX,
    EXTRA_CELL_ACOUSTIC_SPACE,
    EXTRA_RESERVEDMARKERS,
    EXTRA_CELL_TRANSCOUNT,
    EXTRA_WATER_LIGHT_REFS,
    EXTRA_LIT_WATER_REFS,
    EXTRA_RADIO_REPEATER,
    EXTRA_ACTIVATE_LOOP_SOUND,
    EXTRA_PATROL_REF_IN_USE_DATA,
    EXTRA_ASHPILE_REF,
    EXTRA_CREATURE_MOVEMENT_SOUND,
    EXTRA_FOLLOWER_SWIM_BREADCRUMBS,
    EXTRA_ALIAS_INSTANCE_ARRAY,
    EXTRA_LOCATION,
    EXTRA_MASTERLOCATION,
    EXTRA_LOCATIONREFTYPE,
    EXTRA_PROMOTED_REF,
    EXTRA_ANIM_SEQUENCER,
    EXTRA_OUTFIT_ITEM,
    EXTRA_EDITORLOCATION,
    EXTRA_LEVELED_ITEM_BASE,
    EXTRA_LIGHT_DATA,
    EXTRA_SCENE,
    EXTRA_BAD_POSITION,
    EXTRA_HEADTRACKING_WEIGHT,
    EXTRA_FROMALIAS,
    EXTRA_SHOULD_WEAR,
    EXTRA_FAVOR_COST,
    EXTRA_ATTACHED_ARROWS_3D,
    EXTRA_TEXTDISPLAY_DATA,
    EXTRA_ALPHA_CUTOFF,
    EXTRA_ENCHANTMENT,
    EXTRA_SOUL,
    EXTRA_FORCED_TARGET,
    EXTRA_SOUND_OUTPUT,
    EXTRA_UNIQUE_ID,
    EXTRA_FLAGS,
    EXTRA_REFR_PATH,
    EXTRA_DECAL_GROUP,
    EXTRA_LOCK_LIST,
    EXTRA_FORCED_LANDING_MARKER,
    EXTRA_LARGEREF_OWNERCELLS,
    EXTRA_CELL_WATER_ENV_MAP,
    EXTRA_CELL_GRASS_DATA,
    EXTRA_TELEPORT_NAME,
    EXTRA_ACTOR_INTERACTION,
    EXTRA_WATER_DATA,
    EXTRA_WATER_CURRENT_ZONE_DATA,
    EXTRA_ATTACH_REF,
    EXTRA_ATTACH_REF_CHILDREN,
    EXTRA_GROUP_CONSTRAINT,
    EXTRA_SCRIPTED_ANIM_DEPENDENCE,
    EXTRA_CACHED_SCALE,
    EXTRA_RACE_DATA,
    EXTRA_GID_BUFFER,
    EXTRA_MISSING_REF_IDS,
    EXTRA_BENDABLE_SPLINE_PARAMS,
    EXTRA_REFERENCE_GROUP,
    EXTRA_LAYER,
    EXTRA_MOVEMENT_CONTROLLER,
    EXTRA_REFERENCE_CHARACTER_CONTROLLER,
    EXTRA_MATERIAL_SWAP,
    EXTRA_INSTANCE_DATA,
    EXTRA_POWER_ARMOR,
    EXTRA_ACOUSTIC_PARENT,
    EXTRA_INPUT_ENABLE_LAYER,
    EXTRA_PROJECTED_DECAL_DATA,
    EXTRA_WORKSHOP,
    EXTRA_RADIO_RECEIVER,
    EXTRA_CULLED_BONE,
    EXTRA_ACTOR_VALUE_STORAGE,
    EXTRA_DIRECT_AT_TARGET,
    EXTRA_ACTIVATE_TEXT,
    EXTRA_CELL_COMBINEDREFS,
    EXTRA_OBJECT_BREAKABLE,
    EXTRA_SAVED_DYNAMIC_IDLES,
    EXTRA_IGNORED_ATTRACT_KEYWORDS,
    EXTRA_MODRANK,
    EXTRA_INTERIOR_LOD_WORLDSPACE,
    EXTRA_ACTOR_BONE_SCALE_MAP,
    EXTRA_ACTOR_FX_PICK_NODES,
    EXTRA_POWER_ARMOR_PRELOAD,
    EXTRA_ANIM_GRAPH_PRELOAD,
    EXTRA_ANIM_SOUNDS,
    EXTRA_POWER_LINKS,
    EXTRA_SAVED_UNRECOVERABLE_SUBGRAPHS,
    EXTRA_REF_WEAPON_SOUNDS,
    EXTRA_REF_INVESTED_GOLD,
    EXTRA_REF_FURNITURE_ENTRY_DATA,
    EXTRA_VOICE_TYPE,
    EXTRA_DATATYPECOUNT,
};

class BSExtraData {
    friend class BaseExtraList;

public:
    virtual ~BSExtraData() {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    virtual bool CompareForUI(const BSExtraData *apCompare) const;
public:
    BSExtraData(unsigned char acType) : pNext(0), usFlags(0), cEtype(acType) {}
    BSExtraData() : pNext(0), usFlags(0), cEtype(0) {}
    void SetExtraType(unsigned char acType) { cEtype = acType; }
    unsigned char GetExtraType() const { return cEtype; }
    bool Compare(const BSExtraData *apCompare) const;
    void SetFlags(unsigned short ausFlags, bool abTF) { usFlags = abTF ? usFlags | ausFlags : usFlags & ~ausFlags; }
    unsigned short GetFlags(unsigned short ausFlags) const { return usFlags & ausFlags; }
protected:
    void SetNext(BSExtraData *apNext) { pNext = apNext; }
    BSExtraData *GetNext() const { return pNext; }
    BSExtraData *pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class BaseExtraList {
protected:
    void SetHasExtra(unsigned char acType);
    void ClearHasExtra(unsigned char acType);
    static BSExtraData *GetLastExtra(const BaseExtraList *apList, EXTRA_DATA_TYPE aeType);
    static void SetLastExtra(const BaseExtraList *apList, BSExtraData *apExtra);
    static void ClearLastExtra(BaseExtraList *apList, EXTRA_DATA_TYPE aeType);
    static void ClearLastExtraAll(BaseExtraList *apList);
    static void CheckDirty();
    static bool IsHighUseExtra(EXTRA_DATA_TYPE aeType);
public:
    BaseExtraList();
    ~BaseExtraList();
    bool IsExtraListEmpty() const { return pHead == 0; }
    void RemoveAll(bool abDelete);
    void RemoveAllDefault(bool abDelete);
    BSExtraData *AddExtra(BSExtraData *apExtra);
    bool RemoveExtra(unsigned char acType);
    void RemoveExtra(BSExtraData *apExtra, bool abDelete);
    BSExtraData *UnlinkExtra(unsigned char acType);
    void MoveExtraToList(BSExtraData *apExtra, BaseExtraList *apNewList);
    BSExtraData *GetHead() const { return pHead; }
    BSExtraData *GetExtraData(unsigned char acType) const;
    unsigned int ItemsInList() const;
    bool HasExtra(unsigned char acType) const;
protected:
    static BSSpinLock ExtraCritSection;
    static const BaseExtraList *pLastExtraList;
    static BSExtraData *ppLastExtraData[214];
    static unsigned int iThreadDirty;
    static unsigned int iDirty;
    BSExtraData *pHead;
    BSExtraData **ppTail;
    unsigned char *pFlags;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    enum CLEAR_FOR {
        CF_CONTAINER,
        CF_REFERENCE,
    };
    typedef bool (*QualifyingFn)(const BSExtraData *);
    ExtraDataList();
    ~ExtraDataList();
    bool IsExtraListEmpty() const { return !ExtraData.GetHead(); }
    void RemoveAll(bool abDelete) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        ExtraData.RemoveAll(abDelete);
    }
    void RemoveAllDefault(bool abDelete) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        ExtraData.RemoveAllDefault(abDelete);
    }
    BSExtraData *AddExtra(BSExtraData *apExtra) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        return ExtraData.AddExtra(apExtra);
    }
    bool RemoveExtra(unsigned char acType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        return ExtraData.RemoveExtra(acType);
    }
    void RemoveExtra(BSExtraData *apExtra, bool abDelete) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        ExtraData.RemoveExtra(apExtra, abDelete);
    }
    BSExtraData *UnlinkExtra(unsigned char acType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        return ExtraData.HasExtra(acType) ? ExtraData.UnlinkExtra(acType) : 0;
    }
    void MoveExtraToList(BSExtraData *, BaseExtraList *);
    BSExtraData *GetExtraData(unsigned char acType) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> l(ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }
    unsigned int ItemsInList() const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> l(ExtraRWLock);
        return ExtraData.ItemsInList();
    }
    bool HasExtra(unsigned char acType) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> l(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }
    static bool IsCopyableExtra(const BSExtraData *apExtra);
    void RemoveAllCopyableExtra(bool abDelete);
    void RemoveNonPersistentCellData();
    void AddExtraCopy(BSExtraData *apCopy);
    void CopyList(const ExtraDataList *apCopy);
    void DuplicateExtraListForContainer(ExtraDataList *apCopy);
    static bool ShouldClearFor(EXTRA_DATA_TYPE aeType, ExtraDataList::CLEAR_FOR aeFor);
    void ClearListFor(ExtraDataList::CLEAR_FOR aeFor);
    bool CompareList(const ExtraDataList &arCompare, bool (*apQualifyingFn)(const BSExtraData *)) const;
    bool CompareListForContainer(const ExtraDataList &arCompare) const;
    bool CompareListForUI(const ExtraDataList &arCompare) const;
    void Load(TESFile *apFile, TESForm *apOwner);
    void InitItem(TESForm *apOwner);
    ExtraAnimGraphManager *SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arspAnimationGraphManager);
    void AddScriptedAnimDependentRefr(TESObjectREFR &arRefr);
    ExtraStartingPosition *SetStartingPositionPtr(TESObjectREFR *apObject);
    void AddCulledBone(const BSFixedString &aCulledBoneC, const BSFixedString &arParentBoneC);
    void RemoveCulledBone();
    void RemoveCulledBone(const BSFixedString &aCulledBoneC);
    void RemoveCulledBonesForParent(const BSFixedString &arParentBoneC);
    ExtraBiped *SetBipedPtr(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped);
    ExtraLight *SetLight(const REFR_LIGHT &arLightData);
    ExtraLock *SetLockPtr(REFR_LOCK *apLock);
    ExtraTeleport *SetTeleportPtr(DoorTeleportData *apTeleport);
    ExtraMapMarker *SetMapMarkerPtr(MapMarkerData *apMapData);
    void SetRadioData(RADIO_DATA *apData);
    void SetOwnership(TESForm *apOwner, bool abNoCrime);
    void SetOwnershipFormID(unsigned int auiOwner, bool abNoCrime);
    void SetOwnedNoCrime(bool abNoCrime);
    void SetGlobal(TESGlobal *apGlobal);
    void SetRank(int aiRank);
    void SetShouldWear(bool abShould);
    void SetGhost(bool abGhost);
    void SetCanNotWear(bool abCantWear);
    void SetHealth(const TESBoundObject *apObj, float afHealth);
    void SetHealthPerc(float afHealth);
    void SetCount(short aiCount);
    void SetTimeLeft(float afTimeLeft);
    void SetCurrentCharge(float afCharge);
    void SetSoul(SOUL_LEVEL aeVal);
    void SetCachedScale(float af3DScale, float afRefScale);
    void SetScale(float afScale);
    void SetSound(const BSSoundHandle &afSound);
    void SetCreatureAwakeSound(const BGSAwakeSoundData *apNewData);
    void EndCreatureAwakeSound();
    void SetCreatureMovementSound(const BSSoundHandle &afSound);
    void SetActivateLoopSound(const BSSoundHandle &afSound);
    void SetSeedIndex(unsigned char aiSeed);
    void SetPackageStartLocation(TESWorldSpace *apWorld, TESObjectCELL *apIntCell, const NiPoint3 &aPt, float afzrotation);
    void SetReferenceHandles(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOrigRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef);
    void SetOriginalReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOrigRef);
    void SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef);
    void SetPackageExtra(TESPackage *apPack, int aiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abcomplete, bool abactivated, bool abDoneOnce);
    void SetPackageExtraTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetPackageExtraIndex(int aiIndex);
    void SetTrespassPackageExtra(TrespassPackage *apPack);
    void AddToPlayerCrimeList(Crime *, float);
    void SetLevelItemExtra(unsigned int aiLevItemFormID);
    void SetPersistentCell(TESObjectCELL *apCell);
    void SetLightData(const ExtraLightDataStruct &arLightData);
    void SetRagDollData(TESObjectREFR *apRef);
    void SetRagDollDataFromCopy(RagDollData *apRagData);
    void SetRunOnceExtraPackage(TESPackage *apPack, char acDay);
    bool GetPackageExtraDoneOnce();
    void SetPackageExtraActionComplete(bool abFlag);
    void SetDistantDataNormal(const NiPoint3 &aNormal);
    void UpdateDistantData(TESObjectLAND *apLand, const NiPoint3 &aCoord);
    void SetLastFinishedSequence(const char *apSequenceName);
    void SetOutfitItemExtra(BGSOutfit *apOutfit);
    void AddFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afIntendedFollowDistance);
    void AddFollowersUnchecked(ExtraFollower *apFollowerExtra);
    bool HasFollower(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &ahActor) const;
    ExtraFollower *GetFollowerExtra();
    void RemoveFollowerExtra();
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    ExtraTextDisplayData *GetTextData() const;
    ExtraTextDisplayData *UnlinkTextData();
    void SetTextData(BGSMessage *apDisplayNameText, TESQuest *apOwnerQuest, unsigned int auiOwnerInstance);
    void SetOverrideName(const char *apName);
    void ClearMatchingTextData(BGSMessage *apDisplayNameText, TESQuest *apOwnerQuest, TESBoundObject *apObject);
    unsigned int GetModRank() const;
    void SetModRank(unsigned int auiRank);
    void SetActivateText(BGSMessage *apText);
    void AddLargeRefOwnerCell(TESObjectCELL *apCell);
    void RemoveLargeRefOwnerCell(TESObjectCELL *apCell);
    void AddKeywordOverride(const BGSKeyword &arKeyword, bool aKeywordAdded);
    void RemoveKeywordOverride(const BGSKeyword &arKeyword);
    bool GetKeywordOverride(const BGSKeyword &arKeyword, bool &arKeywordAdded) const;
    void ApplyKeywordOverrides(BSScrapArray<const BGSKeyword *> &arOutKeywords) const;
    bool ApplyKeywordOverrides(const BGSKeyword &arKeyword, bool aAlreadyFound) const;
    void SetDisplayNameFromInstanceData(BGSObjectInstanceExtra *pinstextra, TESBoundObject *apObject, const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> &spdata);
    BGSMod::Attachment::Mod *GetLegendaryMod() const;
    unsigned int IncTransCellCount();
    unsigned int DecTransCellCount();
    unsigned int GetTransCellCount() const;
    void SetLockList(TESForm *apList);
    TBO_InstanceData *CreateInstanceData(TESBoundObject *apObject, bool abGenerateName);
    TBO_InstanceData *GetInstanceData() const;
    void SetInstanceData(TBO_InstanceData *apInstanceData, const TESBoundObject *apBaseObject);
    void SetFavorite(char acQuickkeyIndex);
    bool IsFavorite() const;
    char GetQuickkeyIndex() const;
    void ClearFavorite();
    bool GetFromAlias() const;
    void SetFromAlias(TESQuest *apQuest, unsigned int auiAliasID);
    int AddFriendHit();
    int GetFriendHitCount();
    void RemoveFriendHitsExtra();
    void SetHeadTrackTargetExtra(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHeadTrackTargetExtra();
    void SetRefractionPropertyExtra(bool abflag, float afRefractionPower);
    ExtraRefractionProperty *GetRefractionPropertyExtra();
    void SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveOriginalReferenceExtra();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReference() const;
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arReturnedAnimGraphManager) const;
    FILE_POS_ROT *GetStartingPosition();
    const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &GetBiped() const;
    bool GetLight(REFR_LIGHT &aLightOut) const;
    REFR_LOCK *GetLock() const;
    RADIO_DATA *GetRadioData() const;
    DoorTeleportData *GetTeleport() const;
    MapMarkerData *GetMapMarkerData() const;
    TESNPC *GetOwnerNPC();
    TESFaction *GetOwnerFaction() const;
    TESForm *GetOwner() const;
    TESNPC *GetOwnerAsNPC() const;
    Actor *GetOwnerAsRef() const;
    bool HasOwnerRef() const;
    bool GetOwnedNoCrime() const;
    TESForm *GetLockList() const;
    TESGlobal *GetGlobal() const;
    TESObject *GetObjPtr();
    int GetRank() const;
    bool GetShouldWear() const;
    bool GetGhost() const;
    bool GetCanNotWear();
    ExtraLeveledItem *GetLeveledItem() const;
    bool HasLeveledItem() const;
    ExtraOutfitItem *GetOutfitItem() const;
    bool IsBroken() const;
    bool IsDamaged() const;
    float GetHealth(const TESBoundObject *apObj) const;
    float GetHealthPerc() const;
    short GetCount() const;
    float GetTimeLeft() const;
    float GetCurrentCharge() const;
    SOUL_LEVEL GetSoul();
    float GetCached3DScale();
    float GetCachedRefScale();
    float GetScale() const;
    bool GetSound(BSSoundHandle &arResult) const;
    bool GetCreatureAwakeSound(BGSAwakeSoundData &arData) const;
    void GetCreatureMovementSound(BSSoundHandle &result) const;
    void GetActivateLoopSound(BSSoundHandle &result) const;
    unsigned char GetSeedIndex();
    WORLD_LOCATION *GetPackageStartLocation();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReferenceHandle() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
    TESPackage *GetPackageExtra() const;
    bool GetPackageExtraComplete();
    bool GetPackageExtraActivate();
    TrespassPackage *GetTrespassPackage();
    int GetPackageExtraIndex();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetPackageExtraTarget();
    BSSimpleList<Crime *> *GetPlayerCrimeList();
    unsigned int GetExtraLevelItemFormID() const;
    TESObjectCELL *GetPersistentCell() const;
    RagDollData *GetRagDollData();
    const char *GetLastFinishedSequence() const;
    const BGSLocalizedString &GetTeleportName() const;
    BGSMessage *GetTeleportNameMessage() const;
    void SetTeleportNameMessage(BGSMessage *apName);
    char GetExtraRunOnceDay(TESPackage *apPackage);
    void RemoveRunOnceDayPackage(TESPackage *apPackage);
    void CheckRemoveRunOnceDayPackage(char acday);
    bool IsInRunOnceDayPackageList(TESPackage *apPackage);
    NiPoint3 GetDistantDataNormal();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetEnableStateParent() const;
    void SetEnableStateParent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahParent);
    bool IsEnableStateInverse() const;
    void SetEnableStateInverse(bool abVal);
    bool ShouldPopInWhenEnabledByParent();
    void SetPopInWhenEnabledByParent(bool abVal);
    bool ShouldPopOutWhenDisabledByParent();
    void SetPopOutWhenDisabledByParent(bool abVal);
    void SetEnableStateParentFlags(unsigned char acFlags);
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetEnableStateChildren();
    void AddEnableStateChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahChild);
    void RemoveEnableStateChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahChild);
    void GetAttachRef(NiPointer<TESObjectREFR> &arspOutRef) const;
    void SetAttachRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetAttachRefChildren() const;
    bool GetAttachNodeInitialTransform(NiTransform &arOutTrans) const;
    void SetAttachNodeInitialTransform(const NiTransform &arTrans);
    void AddAttachRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahChild);
    void RemoveAttachRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahChild);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetItemDropper() const;
    void SetItemDropper(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahDropper);
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetDroppedItemList();
    void RemoveDroppedItemList();
    void AddDroppedItem(TESObjectREFR *apItem);
    void RemoveDroppedItem(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItem);
    // Calls arFunc(reference) for the dropped items that still exist, and takes the others out of the list.
    template <class Functor>
    void ForEachDroppedItem(const Functor &arFunc) {
        BSSimpleList<BSPointerHandle<TESObjectREFR> > *plist = GetDroppedItemList();
        while (plist && !plist->IsEmpty()) {
            BSPointerHandle<TESObjectREFR> href = plist->GetItem();
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR> > spref(href);
            if (spref) {
                arFunc(spref);
                plist = plist->GetNext();
            } else {
                plist->RemoveHead();
            }
        }
    }
    void GetDroppedWeapon(NiPointer<TESObjectREFR> &aspDroppedWeapOut, const TESBoundObject *apBaseObject);
    static bool GetIsPlayableDroppedWeapon(const TESObjectREFR &arDroppedItem);
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR> &aspDroppedShieldTorchStaffOut);
    TESWaterForm *GetWaterType() const;
    void SetWaterType(TESWaterForm *apWater);
    BGSDecalGroup *GetDecalGroup() const;
    void SetDecalGroup(BGSDecalGroup *apGroup);
    bool HasLocationRefType(const BGSLocationRefType *apType) const;
    void AddLocationRefType(BGSLocationRefType *apType);
    void RemoveLocationRefType(const BGSLocationRefType *apType);
    TESObjectREFR *GetRandomTeleportMarker() const;
    void SetRandomTeleportMarker(TESObjectREFR *apMarker);
    TESLevItem *GetLeveledItemBase() const;
    void SetLeveledItemBase(TESLevItem *apItem);
    ExtraMissingRefIDs *GetOrCreateMissingIDExtra();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAshPileRef();
    void SetAshPileRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const;
    template <class Functor>
    void ForEachLocRefType(const Functor &arFunc) {
        ExtraLocationRefType *pextra = static_cast<ExtraLocationRefType *>(GetExtraData(EXTRA_LOCATIONREFTYPE));
        if (pextra)
            pextra->LocRefTypeA.ForEach(arFunc);
    }

    template <class Functor>
    void ForEachLinkedRef(const Functor &arFunc) {
        ExtraLinkedRef *pextra = static_cast<ExtraLinkedRef *>(GetExtraData(EXTRA_LINKED_REF));
        if (pextra)
            pextra->ForEachPair(arFunc);
    }

    template <class Functor>
    void ForEachLinkedRef(const Functor &arFunc) const {
        ExtraLinkedRef *pextra = static_cast<ExtraLinkedRef *>(GetExtraData(EXTRA_LINKED_REF));
        if (pextra)
            pextra->ForEachPair(arFunc);
    }

    template <class Functor>
    void ForEachLinkedRefChild(Functor &arFunc, BGSKeyword *apKeyword) {
        ExtraLinkedRefChildren *pextra = static_cast<ExtraLinkedRefChildren *>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
        if (pextra) {
            for (ExtraLinkedRefChildren::LinkedRefChild &child : pextra->LinkedChildrenA) {
                if (child.pKeyword == apKeyword) {
                    if (arFunc(child.hREFR) != BSContainer::Continue)
                        break;
                }
            }
        }
    }

    template <class Functor>
    void ForEachLinkedRefChild(const Functor &arFunc, BGSKeyword *apKeyword) const {
        ExtraLinkedRefChildren *pextra = static_cast<ExtraLinkedRefChildren *>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
        if (pextra) {
            for (ExtraLinkedRefChildren::LinkedRefChild &child : pextra->LinkedChildrenA) {
                if (child.pKeyword == apKeyword) {
                    if (arFunc(child.hREFR) != BSContainer::Continue)
                        break;
                }
            }
        }
    }

    template <class Functor>
    void ForEachLinkedRefChildPair(const Functor &arFunc) {
        ExtraLinkedRefChildren *pextra = static_cast<ExtraLinkedRefChildren *>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
        if (pextra) {
            for (ExtraLinkedRefChildren::LinkedRefChild &child : pextra->LinkedChildrenA) {
                if (arFunc(child.pKeyword, child.hREFR) != BSContainer::Continue)
                    break;
            }
        }
    }
    bool GetIsLinkedTo(TESObjectREFR *apRef, BGSKeyword **appByKeyword) const;
    void AddLinkedRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahChild, BGSKeyword *apKeyword);
    void RemoveLinkedRefChild(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahChild, BGSKeyword *apKeyword);
    void SetLinkedRefData(TESObjectREFR *apRef, BGSKeyword *apKeyword, bool aIsFormID);
    void SetLinkedRefsTransient(bool abVal);
    void CleanUpLinkedRefs(TESObjectREFR *apOwner, bool abRemoveFromChildren);
    void ForEachLinkedRefChild(TESObjectREFRDef::ILinkedReferenceFunctor &arFunc);
    TESObjectREFR *GetLinkedRefChild(BGSKeyword *apKeyword, TESObjectREFR *apFindAfter);
    void AddPowerLink(TESObjectREFR &arChild, unsigned int aLinkType);
    void RemovePowerLink(TESObjectREFR &arChild);
    bool IsPowerLink(const unsigned int aFormID) const;
    template <class Functor>
    void ForEachPowerLink(Functor &arFunc) {
        ExtraPowerLinks *pextra = static_cast<ExtraPowerLinks *>(GetExtraData(EXTRA_POWER_LINKS));
        if (pextra) {
            for (ExtraPowerLinks::Element &link : pextra->PowerLinksA) {
                TESObjectREFR *pref = static_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(link.FormID));
                if (arFunc(BSPointerHandle<TESObjectREFR>(pref ? pref->GetHandle() : BSPointerHandle<TESObjectREFR>::hNull),
                           link.LinkType) != BSContainer::Continue)
                    break;
            }
        }
    }

    template <class Functor>
    void ForEachPowerLink(const Functor &arFunc) {
        ExtraPowerLinks *pextra = static_cast<ExtraPowerLinks *>(GetExtraData(EXTRA_POWER_LINKS));
        if (pextra) {
            for (ExtraPowerLinks::Element &link : pextra->PowerLinksA) {
                TESObjectREFR *pref = static_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(link.FormID));
                if (arFunc(BSPointerHandle<TESObjectREFR>(pref ? pref->GetHandle() : BSPointerHandle<TESObjectREFR>::hNull),
                           link.LinkType) != BSContainer::Continue)
                    break;
            }
        }
    }
    BSSimpleList<REF_ACTIVATE_DATA *> *GetActivateParentList() const;
    REF_ACTIVATE_DATA *GetActivateData(TESObjectREFR *apRef);
    void AddActivateParent(TESObjectREFR *apRef);
    void RemoveActivateParent(TESObjectREFR *apRef);
    float GetActivateDelay(TESObjectREFR *apRef);
    void SetActivateDelay(TESObjectREFR *apRef, float afVal);
    bool IsActivateParentOnly() const;
    void SetActivateParentOnly(bool abVal);
    BSSimpleList<REF_ACTIVATE_DATA *> *GetActivateRefChildren();
    void AddActivateRefChild(TESObjectREFR *apChild);
    void RemoveActivateRefChild(TESObjectREFR *apChild);
    void SetActivateChildrenTimer(float afTimer);
    float GetActivateChildrenTimer();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOpenCloseActivateRef();
    void SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    ExtraSayToTopicInfo *GetSayToExtra() const;
    void GetLevCreaMultiplier(float &afOutMult, LeveledListAllBelowForce &aeOutAllBelowForce);
    int GetLevCreaModifier() const;
    void SetLevCreaModifier(int aiVal);
    void SetNoRumors(bool abVal);
    void ClearRumorsExtra();
    bool HasLevCreaCalced() const;
    TESActorBase *GetLevCreaOriginalBase() const;
    TESActorBase *GetLevCreaTemplate(unsigned int auiTemplateUseFlag) const;
    void SetLeveledCreature(TESActorBase *apOriginalBase, TESActorBase **appTemplateA);
    unsigned int GetDetachTime();
    void SetDetachTime(unsigned int aiTime);
    void SetSceneExtra(BGSScene *apScene);
    BGSScene *GetSceneExtra() const;
    void AddBadPositionExtra();
    void RemoveBadPositionExtra();
    bool HasBadPosition();
    ExtraPoison *GetPoisonExtra() const;
    AlchemyItem *GetPoison() const;
    void SetPoison(AlchemyItem *apPoison, unsigned int auiCount);
    unsigned int GetPoisonDoses();
    bool GetSpellEffectLight(REFR_LIGHT &aLightOut) const;
    ExtraLight *SetSpellEffectLight(const REFR_LIGHT &arLightData);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetSpawnContainer() const;
    void SetSpawnContainer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahCont);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAcousticParent() const;
    void SetAcousticParent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aParentSpace);
    BGSEncounterZone *GetEncounterZone() const;
    void SetEncounterZone(BGSEncounterZone *apZone);
    BGSLocation *GetLocation() const;
    void SetLocation(BGSLocation *apLoc);
    BGSLocation *GetEditorLocation() const;
    void SetEditorLocation(BGSLocation *apLoc);
    TESForm *GetEmittanceSource() const;
    void SetEmittanceSource(TESForm *apSource);
    TESObjectREFR *GetMultiBoundRef() const;
    void SetMultiBoundRef(TESObjectREFR *apRef);
    MultiBoundMarkerData *GetMultiBoundData() const;
    void SetMultiBoundData(MultiBoundMarkerData *apData);
    BSMultiBound *GetMultiBound();
    void SetMultiBound(BSMultiBound *apBound);
    BSOcclusionShape *GetOcclusionShape();
    void SetOcclusionShape(BSOcclusionShape *apPlane);
    BSPortal *GetPortal();
    void SetPortal(BSPortal *apPortal);
    BSMultiBoundRoom *GetRoom();
    void SetRoom(BSMultiBoundRoom *apRoom);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLinkedPlaneRef(int aiEdge);
    void SetLinkedPlaneRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, int aiEdge);
    OcclusionPlaneLinkedRefData *GetOcclusionPlaneLinkedRefData();
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData *apData);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetPortalLinkedRoomRef(int aiWhich);
    void SetPortalLinkedRoomRef(int aiWhich, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetRoomLinkedRoomRefList();
    void AddRoomLinkedRoomRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetRoomLinkedPortalRefList();
    void AddRoomLinkedPortalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveRoomLinkedPortalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveRoomLinkedRoomRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool GetRoomIsLinked(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool GetRoomIsMaster();
    void SetRoomIsMaster(bool abValue);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetMasterRoom();
    BGSLightingTemplate *GetRoomLightingTemplate() const;
    TESImageSpace *GetRoomImageSpace() const;
    void SetRoomLightingTemplate(BGSLightingTemplate *apLightingTemplate);
    void SetRoomImageSpace(TESImageSpace *apImageSpace);
    PortalLinkedRefData *GetPortalLinkedRefData();
    void SetPortalLinkedRefData(PortalLinkedRefData *apData);
    RoomRefData *GetRoomLinkedRefData() const;
    void SetRoomLinkedRefData(RoomRefData *apData);
    CollisionData *GetCollisionData() const;
    void SetCollisionData(CollisionData *apCollisionData);
    void SetRadius(float afRadius);
    float GetRadius() const;
    void SetLightFOV(float afFOV);
    float GetLightFOV() const;
    void SetLightFade(float afFade);
    float GetLightFade() const;
    void SetLightEndDistanceCap(float afEndDistanceCap);
    float GetLightEndDistanceCap() const;
    void SetLightShadowDepthBias(float afShadowDepthBias);
    float GetLightShadowDepthBias() const;
    void SetLightSpotNearClip(float afSpotNearClip);
    float GetLightSpotNearClip() const;
    void SetLightVolumetricIntensity(float afVolumetricIntensity);
    float GetLightVolumetricIntensity() const;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *GetReflectedRefs();
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *GetReflectorRefs();
    void SetReflectedByRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue);
    void SetReflectsRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue);
    void RemoveAllReflectedByRefs();
    BSSimpleList<TESObjectREFR *> *GetWaterLightRefs();
    BSSimpleList<TESObjectREFR *> *GetLitWaterRefs();
    void SetWaterLightRef(TESObjectREFR *apRef, bool bValue);
    void SetLitWaterRef(TESObjectREFR *apRef, bool bValue);
    void RemoveAllLitWaterRefs();
    void SetPrimitive(BGSPrimitive *apPrimitive);
    BGSPrimitive *GetPrimitive() const;
    void SetPatrolRefData(PatrolRefData *apPatrolRefData);
    PatrolRefData *GetPatrolRefData() const;
    void RemovePatrolRefData();
    void SetActorPackageData(ActorPackageData *apData);
    ActorPackageData *GetActorPackageData();
    void RemoveActorPackageData();
    void SetExtraSayTopicInfoOnceADayExtra(SayOnceTopicInfos *apInfo);
    ExtraSayTopicInfoOnceADay *GetExtraSayTopicInfoOnceADayExtra();
    void RemoveExtraSayTopicInfoOnceADayExtra();
    void SetExtraSayToTopicDialogueItem(DialogueItem *apItem, const BGSSoundOutput *apSoundOutput, const BGSSoundCategory *apCategory);
    void RemoveExtraSayToInfoExtra();
    void SetExtraSayToTopicOnExtra(TESTopic *apTopic);
    TESTopic *GetExtraSayToTopic();
    DialogueItem *GetExtraSayToTopicDialogueItem();
    TESTopicInfo *GetExtraSayToTopicInfo();
    void SetExtraSayToTopicSoundID(unsigned int aSoundID);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPlaceableWater();
    bool SetPatrolRefInUse(TESObjectREFR *apUser);
    bool GetPatrolRefCanBeUsedBy(const TESObjectREFR *apUser);
    ExtraFollowerSwimBreadcrumbs *GetOrCreateExtraFollowerSwimBreadcrumbs();
    ExtraFollowerSwimBreadcrumbs *GetExtraFollowerSwimBreadcrumbs();
    void RemoveFollowerSwimBreadcrumbs();
    float GetNorthRotation();
    void SetNorthRotation(float afVal);
    SeenData *GetSeenData() const;
    void SetSeenData(SeenData *apData);
    void RemoveStartingPositionPtr();
    void RemoveAnimationGraphManager() {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        ExtraData.RemoveExtra(EXTRA_HAVOKANIM);
    }
    void RemoveScriptedAnimDependentRefr(TESObjectREFR &arRefr);
    void RemoveBipedPtr();
    void RemoveLightPtr();
    void RemoveSpellEffectLightPtr();
    void RemoveLockPtr();
    void RemoveTeleportPtr();
    void RemoveObjPtr();
    void RemoveActionPtr();
    void RemoveOwnership();
    void RemoveGlobal();
    void RemoveRank();
    void RemoveGhost();
    void RemoveHealth();
    void RemoveUses();
    void RemoveCount();
    void RemoveTimeLeft();
    void RemoveCharge();
    void RemovePoison();
    void RemoveScale();
    void RemoveCellCoord();
    void RemoveCellLighting();
    void RemoveCell3D();
    void RemovePathGrid();
    void RemoveSeedIndex();
    void RemovePackageStartLocation();
    void RemoveReferenceHandle();
    void RemovePackageExtra();
    void RemoveTrespassPackage();
    void RemovePlayerCrimeListExtra(Actor *apActor);
    void RemoveLevelItemExtra();
    void RemoveOutfitItemExtra();
    void RemoveExtraRunOncePackageList();
    void RemoveCannotWearExtra();
    void RemoveLastFinishedSequence();
    void RemoveSayToInfoExtra();
    void ClearTrespassPackage(TESPackage *apPackage);
    void SetCell3D(NiNode *apObjectRoot);
    NiNode *GetCell3D();
    void RemoveHavok();
    void SetbhkWorld(bhkWorld *apWorld);
    bhkWorld *GetbhkWorld() const;
    void SetCellHfCollision(CellHfCollision *apHeightField);
    CellHfCollision *GetCellHfCollision() const;
    void SetRegionList(TESRegionList *apList);
    TESRegionList *GetRegionList();
    void SetMusicType(BGSMusicType *apType);
    BGSMusicType *GetMusicType() const;
    void SetAcousticSpace(BGSAcousticSpace *apSpace);
    BGSAcousticSpace *GetAcousticSpace();
    void SetSkyRegion(TESRegion *apRegion);
    TESRegion *GetSkyRegion() const;
    void SetImageSpace(TESImageSpace *apImageSpace);
    TESImageSpace *GetImageSpace() const;
    void SetGodRays(BGSGodRays *apGodRays);
    BGSGodRays *GetGodRays() const;
    void SetModelSwap(TESModel *apModelSwap, TESForm *apModelSwapForm);
    TESModel *GetModelSwap() const;
    void RemoveModelSwap();
    ExtraNavMeshPortal *GetNavMeshPortal();
    void SetNavMeshPortal(ExtraNavMeshPortal *apPortal);
    void RemoveNavMeshPortal();
    void SetSavedAnimation(const BGSLoadGameSubBuffer &arBuffer);
    BGSLoadGameSubBuffer *GetSavedAnimation() const;
    bool RestoreSavedAnimation(TESObjectREFR *apRef);
    void RemoveSavedAnimation();
    void SetSavedHavokData(const BGSLoadGameSubBuffer &arBuffer);
    const BGSLoadGameSubBuffer &GetSavedHavokData() const;
    bool RestoreSavedHavokData(TESObjectREFR *apRef);
    void RemoveSavedHavokData();
    void SetTalkToPlayer(bool abTalk);
    ExtraCanTalkToPlayer *GetTalkToPlayer() const;
    void RemoveTalkToPlayer();
    void RemoveEditorID();
    void SetEditorID(const char *apEditorID);
    const char *GetEditorID() const;
    NiPoint3 GetStartingAngle(TESObjectREFR *apObject);
    NiPoint3 GetStartingLocation(TESObjectREFR *apObject);
    NiPoint3 *GetStartingAnglePtr(TESObjectREFR *apObject);
    NiPoint3 *GetStartingLocationPtr(TESObjectREFR *apObject);
    const NiPoint3 &SetStartingLocation(TESObjectREFR *apObject, const NiPoint3 &arNewLocation, const NiPoint3 &arNewAngle, BGSLocation *apLocation);
    void SetStartingWorldOrCell(TESForm *apWorldOrCell);
    void SetStartingWorldOrCellForRef(TESObjectREFR *apRef);
    TESForm *GetStartingWorldOrCell();
    void RemoveStartingWorldOrCell();
    unsigned int GetActionFlag() const;
    bool GetAction(OBJECT_ACTION aeType) const;
    void RunActions();
    void SetActionFlag(OBJECT_ACTION aeType);
    void SetAction(OBJECT_ACTION aeType);
    void ClearAction(OBJECT_ACTION aeType);
    void ToggleAction(OBJECT_ACTION aeType);
    void SetActionRef(TESObjectREFR *apRefIn);
    void SetActionAndRef(OBJECT_ACTION aeType, TESObjectREFR *apRefIn);
    TESObjectREFR *GetActionRef();
    float GetObjectHealth();
    void SetObjectHealth(float afHealth);
    void RemoveObjectHealth();
    void AddFactionChangesExtra(const ExtraFactionChanges &arCopyFrom);
    void AddFactionChangesExtra();
    ExtraFactionChanges *GetFactionChangesExtra() const;
    void RemoveFactionChangesExtra();
    void AddCrimeFaction(TESFaction *apFaction);
    void AddOverrideRangeExtra(float afMinDist, float afMaxDist);
    void RemoveOverrideRangeExtra();
    ExtraRangedDistOverride *GetOverrideRangeExtra();
    float GetOverrideRangeMaxDistance();
    float GetOverrideRangeMinDistance();
    void AddSoundOutputOverrideExtra(BGSSoundOutput *apSound);
    void RemoveSoundOutputOverrideExtra();
    ExtraRangedDistOverride *GetSoundOutputOverrideExtra();
    BGSSoundOutput *GetSoundOutputOverride();
    ExtraDismemberedLimbs *AddDismembermentExtra();
    ExtraDismemberedLimbs *GetDismembermentExtra();
    bool HasDismembermentExtra() const { return HasExtra(EXTRA_DISMEMBERED_LIMBS); }
    void RemoveDismembermentExtra();
    ExtraActorCause *GetActorCauseExtra() const;
    void SetActorCauseExtra(ActorCause *apActorCause);
    TESCombatStyle *GetCombatStyle() const;
    void SetCombatStyle(TESCombatStyle *apCombatStyle);
    unsigned int GetAmmoCount() const;
    void SetAmmoCount(unsigned int auiCount);
    void AddGuard(Actor *apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);
    void RemoveGuard(Actor *apActor);
    void NotifyGuardsAboutActivation(TESObjectREFR *apObject, TESObjectREFR *apActionRef, bool abRemoveOnNotify);
    void SetIgnoredBySandbox(bool abVal);
    bool GetIgnoredBySandbox() const;
    void SetHeadTrackingWeight(float afWeight);
    float GetHeadTrackingWeight() const;
    void SetFavorCost(float afCost);
    float GetFavorCost() const;
    void GetUniqueID(unsigned short &ausOutUniqueID, unsigned int &auiOutBaseID) const;
    void SetUniqueID(unsigned short ausUniqueID, unsigned int auiBaseID);
    void SetHorse(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHorse() const;
    void SetForcedLandingMarker(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetForcedLandingMarker();
    void SetForcedTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetForcedTarget();
    void AddAttachedArrow3D(NiPointer<NiAVObject> &arsp3D, BGSProjectile *apSource);
    void RemoveAttachedArrow3D();
    void SetAlphaCutoff(unsigned char aucCutoff, unsigned char aucOriginalCutoff);
    unsigned char GetAlphaCutoff() const;
    unsigned char GetAlphaCutoffOriginal() const;
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
    bool GetExtraFlag(EXTRA_FLAGS_ENUM aeFlag) const;
    ExtraAliasInstanceArray *GetExtraAliasInstanceArray() const;
    void AddAliasToExtraInstanceArray(TESQuest *apQuest, const BGSRefAlias *apAlias, const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apPackageArrayA);
    void RemoveAliasFromExtraInstanceArray(const BGSRefAlias *apAlias);
    void RemoveExtraAliasInstanceArray();
    void PrinttoDebugTextAliasInstancePackageLists(IDebugText *apDebugText);
    void ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor &arkFunctor) const;
    bool HasKeyWordOnAlias(const BGSKeyword *apKeyword) const;
    bool HasQuestObjectAlias() const;
    bool HasAlias() const;
    bool IsEssentialFromAlias() const;
    bool IsProtectedFromAlias() const;
    unsigned int GetAliasID(TESQuest *apQuest) const;
    BGSVoiceType *GetForcedVoiceType() const;
    bool IsInAlias(const BGSRefAlias *apAlias) const;
    TESPackage *GetCurrentAliasPackage(Actor *apActor);
    void AddPromotedRefOwner(TESForm *apOwner);
    bool RemovePromotedRefOwner(TESForm *apOwner);
    bool IsPromotedRefOwner(TESForm *apOwner) const;
    void SetEnchantmentData(EnchantmentItem *apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip);
    EnchantmentItem *GetEnchantment() const;
    unsigned short GetBaseCharge() const;
    bool GetRemoveEnchantmentOnUnequip() const;
    const char *GetWaterEnvMapName();
    void SetWaterEnvMap(const char *apName);
    void RemoveWaterEnvMap();
    bool GetGIDBuffer(unsigned char *&arpOutBuffer, unsigned int &arOutBufferSize);
    void FreeGIDBuffer();
    BSTArray<CellGrassData *, BSTArrayHeapAllocator> *GetGrassHandleArray(bool abMustExist);
    void ClearGrassHandleArray();
    void SetAddGrassTask(AddCellGrassTask *apTask);
    void GetAddGrassTask(NiPointer<AddCellGrassTask> &arTask);
    void RemoveAddGrassTask();
    void SetInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &arspInteraction);
    void GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &arspOut) const;
    void RevertInteraction(Actor *apActor);
    void AddInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &arspInteraction);
    void RemoveInteractionByRider(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &arRiderHandle);
    void CreatePowerArmorExtraData();
    void DestroyPowerArmorExtraData();
    bool SetPowerArmorHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arPowerArmorFurnitureHandle);
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arPowerArmorFurnitureHandle) const;
    void SetPowerArmorCollisionGroup(const unsigned int auiPowerArmorCollisionGroup);
    bool GetPowerArmorCollisionGroup(unsigned int &arArmorCollisionGroup) const;
    void SetPowerArmorRace(TESRace *pRace);
    TESRace *GetPowerArmorRace() const;
    char GetPowerArmorState() const;
    void SetPowerArmorState(char acNewState);
    bool GetCanExitPowerArmor() const;
    void SetCanExitPowerArmor(bool abCanExit);
    void SetWater(BGSWaterCollisionManager::BGSWaterUpdateI *apWater);
    BGSWaterCollisionManager::BGSWaterUpdateI *GetWater() const;
    void SetWaterCurrentLinearVelocity(const NiPoint3 &arVelocity);
    void SetWaterCurrentAngularVelocity(const NiPoint3 &arVelocity);
    void GetWaterCurrentLinearVelocity(NiPoint3 &arVelocity) const;
    void GetWaterCurrentAngularVelocity(NiPoint3 &arVelocity) const;
    BSCurrent::ActionArray *GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize);
    void ClearWaterCurrentActionArray();
    void SetWaterCurrentZoneLinearVelocity(const NiPoint3 &arVelocity);
    void SetWaterCurrentZoneAngularVelocity(const NiPoint3 &arVelocity);
    void GetWaterCurrentZoneLinearVelocity(NiPoint3 &arVelocity) const;
    void GetWaterCurrentZoneAngularVelocity(NiPoint3 &arVelocity) const;
    void AddGroupConstraint(int aiConstraintType, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahEntityB, const BSFixedString &arAttachNodeNameA, const BSFixedString &arAttachNodeNameB, const NiPoint3 &arConstraintOffsetA, const NiPoint3 &arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB);
    bool GetBendableSplineInfo(float *apfThickness, float *apfSlack, NiPoint3 *apHalfExtents, bool *apDetachedEnd) const;
    void SetBendableSplineInfo(const float *apThickness, const float *apSlack, const NiPoint3 *apHalfExtents, const bool *apDetachedEnd);
    void CopyBendableSplineInfo(const TESObjectREFR &arSource);
    void SetMaterialSwap(BGSMaterialSwap *apSwap);
    BGSMaterialSwap *GetMaterialSwap() const;
    void SetInputEnableLayer(const BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> &apLayer);
    void GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> &arpLayer) const;
    void SetDirectAtTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    void GetDirectAtTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arhTarget) const;
    float GetProjectedDecalWidthScale() const;
    float GetProjectedDecalHeightScale() const;
    void SetProjectedDecalWidthScale(float afScale);
    void SetProjectedDecalHeightScale(float afScale);
    void SetSavedDynamicIdles(const BSFixedString &arProjectNameC, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSavedIdleFilenameAC);
    bool GetSavedDynamicIdles(BSFixedString &arProjectName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSavedIdleFilenameA) const;
    void SetSavedUnrecoverableSubgraphs(const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &arSavedActiveButReleasedSubgraphAC, const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &arLoadedButToBeReplacedBehaviorRootAC);
    bool GetSavedUnrecoverableSubgraphs(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &arSavedActiveButReleasedSubgraphA, BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &arLoadedButToBeReplacedBehaviorRootA) const;
    void SetSavedActiveButReleasedSubgraphHandles(const BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32> &arSavedActiveButReleasedSubgraphHandleAC);
    bool GetSavedActiveButReleasedSubgraphHandles(BSTSmallArray<SubgraphHandle, 2> &arSavedActiveButReleasedSubgraphHandleA) const;
    void ClearUnrecoverableSubgraphs();
    bool QAttractionKeywordIgnored(const BGSKeyword *apKeyword) const;
    void AddIgnoredAttractionKeyword(const BGSKeyword *apKeyword);
    void RemoveIgnoredAttractionKeyword(const BGSKeyword *apKeyword);
    void ClearIgnoredAttractionKeywords();
    TESWorldSpace *GetInteriorLODWorldSpace() const;
    void SetInteriorLODWorldSpace(TESWorldSpace *apWorldSpace);
    void GetInteriorLODWorldSpaceOffset(NiPoint3 &arkOffset) const;
    void SetInteriorLODWorldSpaceOffset(const NiPoint3 &arkOffset);
    bool IsUsingAnimPreloadData() const;
    bool GetEssentialOverridden(bool &arEssential);
    bool GetProtectedOverridden(bool &arProtected);
    void OverrideEssential(bool aEssential);
    void OverrideProtected(bool aProtected);
    unsigned int GetExtraInvestedGold() const;
    void AddExtraInvestedGold(unsigned int aInvestment);
    void CreateFurnitureEntryData(const IKeywordFormBase &arRefrC, IO_TASK_PRIORITY arParent);
    void CreateFurnitureEntryData(const IKeywordFormBase &arRefrC, QueuedFile &arParent);
    void ClearFurnitureEntryData() {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
        ExtraData.RemoveExtra(EXTRA_REF_FURNITURE_ENTRY_DATA);
    }
    void SetOverrideVoiceType(BGSVoiceType *apVoiceType);
    BGSVoiceType *GetOverrideVoiceType() const;
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *GetBoneScaleMap() const;
    void SetBoneScaleMap(BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *apMap);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    void RevertUnsavedExtra(BGSLoadFormBuffer *apLoadGameBuffer);
    void VerifyExtraData() const;
    BSReadWriteLock &QReadWriteLock() const { return ExtraRWLock; }
    void SetFXPickNodes(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32> *apNodes);
protected:
    void ClearLinkedRefs();
    void AddLinkedRefChildren(TESObjectREFR *apOwner);
private:
    BSExtraData *GetHead() const { return ExtraData.GetHead(); }
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};
