#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/aitimer.h"
#include "game/magic/magiccaster.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/formcomponents/testexture.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class AITimeStamp;
class Actor;
class ActorCause;
class ActorPackageData;
class AddCellGrassTask;
class AlchemyItem;
class BGSAnimationSequencer;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEncounterZone;
class BGSKeyword;
class BGSLightingTemplate;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSLocation;
class BGSLocationRefType;
class BGSMaterialSwap;
class BGSMessage;
class BGSObjectInstance;
class BGSPrimitive;
class BGSProjectile;
class BGSRefAlias;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BGSScene;
class BGSSoundCategory;
class BGSSoundKeywordMapping;
class BGSSoundOutput;
class BGSVoiceType;
class BSAnimationGraphManager;
class BSFixedString;
class BSInputEnableLayer;
class BSInstanceTriShape;
class BSLight;
class BSLines;
class BSMultiBound;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;
class BSSpinLock;
class BSTArrayHeapAllocator;
class BSUInt128;
class BShkbAnimationGraph;
class BipedAnim;
class CollisionData;
class Crime;
class DialogueItem;
class DismemberedLimb;
class DoorTeleportData;
class EnchantmentItem;
class ExtraActorValueStorage;
class ExtraAnimSounds;
class ExtraBoneScaleMap;
class ExtraCreatureAwakeSound;
class ExtraDirectAtTarget;
class ExtraDismemberedLimbs;
class ExtraFXPickNodes;
class ExtraFactionChanges;
class ExtraFlags;
class ExtraFurnitureEntryData;
class ExtraIgnoredAttractKeywords;
class ExtraInputEnableLayer;
class ExtraInstanceData;
class ExtraInteraction;
class ExtraInteriorLODWorldspace;
class ExtraKeywords;
class ExtraMultiBound;
class ExtraObjectBreakable;
class ExtraObjectSavedDynamicIdles;
class ExtraObjectSavedUnrecoverableSubgraphs;
class ExtraPowerArmor;
class ExtraProjectedDecalData;
class ExtraRadioReceiver;
class ExtraRangedDistOverride;
class ExtraRefWeaponSounds;
class ExtraRoom;
class ExtraSoundOutputOverride;
class ExtraTextDisplayData;
class GameSettingCollection;
class IDebugText;
class IKeywordFormBase;
class LipSynchAnim;
class MapMarkerData;
class MultiBoundMarkerData;
class NavMesh;
class NiAVObject;
class NiControllerSequence;
class NiLight;
class NiPoint3;
class OcclusionPlaneLinkedRefData;
class PatrolRefData;
class PortalLinkedRefData;
class QueuedFile;
class RagDollData;
class RefrInteraction;
class RoomRefData;
class SayOnceTopicInfos;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESCombatStyle;
class TESFaction;
class TESFile;
class TESForm;
class TESGlobal;
class TESImageSpace;
class TESKey;
class TESLevItem;
class TESModel;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectREFR;
class TESPackage;
class TESQuest;
class TESRace;
class TESTopic;
class TESTopicInfo;
class TESWorldSpace;
class TrespassPackage;
class bhkNPCollisionObject;
struct BGSAwakeSoundData;
struct BGSRefAliasInstanceData;
struct BSTObjectArenaHeapAlloc;
struct BSTObjectArenaScrapAlloc;
struct CellGrassData;
struct ExtraFollowerSwimBreadcrumb;
struct FACTION_RANK;
struct MarkerUsedData;
struct NAVMESH_PORTAL;
struct OCCLUSION_PLANE_DATA;
struct OWNERSHIP_DATA;
struct RADIO_DATA;
struct REFR_LIGHT;
struct REFR_LOCK;
struct REF_ACTIVATE_DATA;
struct REF_REFLECTED_DATA;
struct REF_REFLECTOR_DATA;
struct RunOncePackage;
struct SubGraphData;
struct SubgraphHandle;
struct SubgraphIdentifier;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;
template <class T> class SettingT;
template <class T> struct BSTSmartPointerGamebryoRefCount;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSWaterCollisionManager { class BGSWaterUpdateI; }
namespace BSCurrent { class Action; class ActionArray; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSStreamer { class ScrapStreamer; }
namespace BShkbHkxDB { class QueuedHandles; }
namespace LipSynchAnimDB { struct DBTraits; }
namespace TESObjectREFRDef { class IAliasFunctor; }

class ExtraAnimGraphManager : public BSExtraData {
public:
    ExtraAnimGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr);
    virtual ~ExtraAnimGraphManager();
    bool QAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arReturnedAnimGraphMgr) const;
    void SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr);
    float QAnimatedRefTimer() const;
    void SetAnimatedRefTimer(const float afTimerC);
    bool QForceUpdateOnce() const;
    void SetForceUpdateOnce(const bool abForceUpdateOnceC);
private:
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimGraphMgr;  // 0x18
    float fAnimatedRefMapTimer;  // 0x20
    bool bForceUpdateOnce;  // 0x24
};

class DismemberedLimb {
public:
    DismemberedLimb();
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectArray;  // 0x0
    BSFixedString DismemberRoot;  // 0x18
    float fOffset;  // 0x20
    unsigned char cLimb;  // 0x24
    bool bLimbExploded;  // 0x25
    bool bObjectArrayIdentical;  // 0x26
    bool bLimbRemoved;  // 0x27
    bool bDisintegrationEffect;  // 0x28
};

class ExtraDismemberedLimbs : public BSExtraData {
public:
    ExtraDismemberedLimbs();
    virtual ~ExtraDismemberedLimbs();
    bool Dismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    bool QAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void ClearAppliedTo3D();
    void Dismember(TESObjectREFR * apRef, BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abExplodedLimb, const BSFixedString & arSeverRoot, float afOffset);
    void RemoveLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved);
    unsigned int GetDismemberedLimbCount() const;
    DismemberedLimb * GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aiIndex) const;
    DismemberedLimb * GetDismemberedLimb(unsigned int aiIndex) const;
    void SetCauseofDeath(BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath);
    BGSBodyPartDefs::CAUSE_OF_DEATH GetCauseofDeath() const;
    void SetDeathObject(TESForm * apObject);
    TESForm * GetDeathObject() const;
    void SetLastHitLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    BGSBodyPartDefs::LIMB_ENUM GetLastHitLimb() const;
    void SetEaten(bool abflag);
    bool GetEaten() const;
    bool GetExplodedTorso();
    bool CheckDismemberedLimbsIdentical(ExtraDismemberedLimbs * apDismemberedLimbs);
    unsigned short sLimbs;  // 0x18
    unsigned short AppliedTo3D;  // 0x1a
    bool bEaten;  // 0x1c
    BSTArray<DismemberedLimb *, BSTArrayHeapAllocator> DismemberedLimbs;  // 0x20
    TESForm * pDeathObject;  // 0x38
    BGSBodyPartDefs::CAUSE_OF_DEATH eCauseofDeath;  // 0x40
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;  // 0x44
};

class ExtraCulledBone : public BSExtraData {
public:
    typedef BSTTuple<BSFixedString, BSFixedString> CulledBoneInfo;
    ExtraCulledBone(const BSFixedString & arCulledBone, const BSFixedString & arParentBone);
    ExtraCulledBone();
    virtual ~ExtraCulledBone();
    void AddCulledBone(const BSFixedString & arCulledBoneC, const BSFixedString & arParentBoneC);
    void RemoveCulledBone(const BSFixedString & arCulledBoneC);
    void RemoveCulledBonesForParent(const BSFixedString & arParentBoneC);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> CulledBoneA;  // 0x18
};

class ExtraBiped : public BSExtraData {
public:
    ExtraBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped);
    virtual ~ExtraBiped();
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;  // 0x18
};

struct REFR_LIGHT {
    NiPointer<NiLight> spLight;  // 0x0
    NiPointer<BSLight> spBSLight;  // 0x8
    float fWantDimmer;  // 0x10
};

class ExtraLight : public BSExtraData {
public:
    ExtraLight(const REFR_LIGHT & arLightData);
    virtual ~ExtraLight();
    REFR_LIGHT LightData;  // 0x18
};

class ExtraFollower : public BSExtraData {
public:
    struct FollowerInfo {
        bool operator==(const ExtraFollower::FollowerInfo &) const;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
        float fIntendedFollowDistance;  // 0x4
    };
    struct Compare {
        bool operator()(const ExtraFollower::FollowerInfo & arThis, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & arThat) const;
    };
    ExtraFollower();
    void RemoveNonFollowers(Actor & arLeader);
    BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray;  // 0x18
};

enum LOCK_LEVEL {
    LL_UNLOCKED = -1,
    LL_EASY,
    LL_AVERAGE,
    LL_HARD,
    LL_VERYHARD,
    LL_REQUIRES_KEY,
    LL_INACCESSIBLE,
    LL_TERMINAL,
    LL_BARRED,
    LL_CHAINED,
    LL_COUNT,
};

struct REFR_LOCK {
    REFR_LOCK();
    LOCK_LEVEL GetLockLevel(TESObjectREFR * apOwner) const;
    void SetLockLevel(LOCK_LEVEL);
    int GetLevel(TESObjectREFR * apOwner) const;
    bool IsLocked() const;
    void SetLocked(bool abLocked);
    bool IsBroken() const;
    static bool IsInaccessible(LOCK_LEVEL aeLevel);
    bool QLeveled() const;
    void SetLeveled(bool abLeveled);
    static LOCK_LEVEL NumericValueToEnum(int aiVal);
    static unsigned char EnumToNumericValue(LOCK_LEVEL aeVal);
    unsigned char cBaseLevel;  // 0x0
    TESKey * pKey;  // 0x8
    char cFlags;  // 0x10
    unsigned int uiNumTries;  // 0x14
};

class ExtraLock : public BSExtraData {
public:
    ExtraLock(REFR_LOCK * apLock);
    ExtraLock();
    virtual ~ExtraLock();
    void LockDoor();
    void UnLockDoor();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    REFR_LOCK * pLock;  // 0x18
};

class ExtraLeveledCreature : public BSExtraData {
public:
    ExtraLeveledCreature();
    TESActorBase * pOriginalBase;  // 0x18
    TESActorBase * pTemplateA[13];  // 0x20
};

class ExtraFromAlias : public BSExtraData {
public:
    ExtraFromAlias();
    TESQuest * pQuest;  // 0x18
    unsigned int uiAliasID;  // 0x20
};

class ExtraOpenCloseActivateRef : public BSExtraData {
public:
    ExtraOpenCloseActivateRef();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;  // 0x18
};

class ExtraTeleport : public BSExtraData {
public:
    ExtraTeleport(DoorTeleportData * apTeleport);
    ExtraTeleport();
    virtual ~ExtraTeleport();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    DoorTeleportData * pTeleportData;  // 0x18
};

class ExtraTeleportName : public BSExtraData {
public:
    ExtraTeleportName();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSMessage * pMessage;  // 0x18
};

class ExtraMapMarker : public BSExtraData {
public:
    ExtraMapMarker(MapMarkerData * apMapData);
    ExtraMapMarker();
    virtual ~ExtraMapMarker();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    MapMarkerData * pMapData;  // 0x18
};

class ExtraAction : public BSExtraData {
public:
    ExtraAction(unsigned char aFlag, TESObjectREFR * apActionRef);
    ExtraAction(TESObjectREFR * aFlag);
    ExtraAction(unsigned char aFlag);
    ExtraAction();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned char eAction;  // 0x18
    TESObjectREFR * pActionRef;  // 0x20
};

class ExtraStartingPosition : public BSExtraData {
public:
    ExtraStartingPosition(TESObjectREFR * apRef);
    ExtraStartingPosition(BGSLocation * apRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    FILE_POS_ROT startPosition;  // 0x18
    BGSLocation * pLocation;  // 0x30
};

class ExtraOriginalReference : public BSExtraData {
public:
    ExtraOriginalReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QReference() const;
protected:
    void SetReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;  // 0x18
};

struct OWNERSHIP_DATA {
    OWNERSHIP_DATA();
    void Copy(OWNERSHIP_DATA & arCopy);
    TESForm * pOwner;  // 0x0
    unsigned int uiRefOwnerID;  // 0x8
    bool bNoCrime;  // 0xc
};

class ExtraOwnership : public BSExtraData {
public:
    ExtraOwnership();
    void Load(TESFile * apFile);
    void SetOwner(TESForm * apOwner);
    void SetOwnerFormID(unsigned int aiOwner);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    OWNERSHIP_DATA Data;  // 0x18
};

class ExtraLockList : public BSExtraData {
public:
    ExtraLockList(TESForm * apList);
    ExtraLockList();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESForm * pList;  // 0x18
};

class ExtraGlobal : public BSExtraData {
public:
    ExtraGlobal(TESGlobal * apGlobal);
    ExtraGlobal();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESGlobal * pGlobal;  // 0x18
};

class ExtraRank : public BSExtraData {
public:
    ExtraRank(int aiRank);
    ExtraRank();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    int iRank;  // 0x18
};

class ExtraCount : public BSExtraData {
public:
    ExtraCount(short aiCount);
    ExtraCount();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    short iCount;  // 0x18
};

class ExtraGhost : public BSExtraData {
public:
    ExtraGhost(bool abGhost);
    ExtraGhost();
    bool bGhost;  // 0x18
};

class ExtraShouldWear : public BSExtraData {
public:
    ExtraShouldWear();
    virtual ~ExtraShouldWear();
};

class ExtraCannotWear : public BSExtraData {
public:
    ExtraCannotWear();
};

class ExtraHealth : public BSExtraData {
public:
    struct HealthPrefixGameSettings {
        SettingT<GameSettingCollection> * pHealthGS;  // 0x0
        SettingT<GameSettingCollection> * pPrefixWeapGS;  // 0x8
        SettingT<GameSettingCollection> * pPrefixArmoGS;  // 0x10
    };
    ExtraHealth(float afHealth);
    ExtraHealth();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    static const unsigned int HEALTH_PREFIX_COUNT;
    static ExtraHealth::HealthPrefixGameSettings HealthPrefixData[6];
    float fHealth;  // 0x18
};

class ExtraTimeLeft : public BSExtraData {
public:
    ExtraTimeLeft(float afTime);
    ExtraTimeLeft();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    float fTime;  // 0x18
};

class ExtraCharge : public BSExtraData {
public:
    ExtraCharge(float afCharge);
    ExtraCharge();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    float fCharge;  // 0x18
};

class ExtraSoul : public BSExtraData {
public:
    ExtraSoul(SOUL_LEVEL aeSoul);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    char cSoul;  // 0x18
};

class ExtraScale : public BSExtraData {
public:
    ExtraScale(float afScale);
    ExtraScale();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    float fScale;  // 0x18
};

class ExtraCachedScale : public BSExtraData {
public:
    ExtraCachedScale(float af3DScale, float afRefScale);
    ExtraCachedScale();
    float f3DScale;  // 0x18
    float fRefScale;  // 0x1c
};

class ExtraFavorite : public BSExtraData {
public:
    ExtraFavorite(char acQuickkeyIndex);
    ExtraFavorite();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    static const char FAV_NONE;
    static const char FAV_DEFAULT;
    char cQuickkeyIndex;  // 0x18
};

class ExtraSeed : public BSExtraData {
public:
    ExtraSeed(unsigned char aiSeed);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned char iSeed;  // 0x18
};

struct WORLD_LOCATION {
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    TESForm * pLocationForm;  // 0x0
    NiPoint3 locPt;  // 0x8
    float fZRot;  // 0x14
};

class ExtraPackageStartLocation : public BSExtraData {
public:
    ExtraPackageStartLocation(TESWorldSpace * apWorld, TESObjectCELL * apIntCell, const NiPoint3 & aPt, float afzrotation);
    ExtraPackageStartLocation();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    WORLD_LOCATION worldLoc;  // 0x18
};

class ExtraReferenceHandles : public BSExtraData {
public:
    ExtraReferenceHandles();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QOriginalReference() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QContainerReference() const;
protected:
    void SetOrigReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetContReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOriginalRef;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;  // 0x1c
};

class ExtraMasterFileCell : public BSExtraData {
public:
    ExtraMasterFileCell(TESObjectCELL * apCell);
    TESObjectCELL * pMasterFileCell;  // 0x18
};

class ExtraLocation : public BSExtraData {
public:
    ExtraLocation(BGSLocation * apLoc);
    ExtraLocation();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSLocation * pLocation;  // 0x18
};

class ExtraMasterLocation : public BSExtraData {
public:
    ExtraMasterLocation(BGSLocation * apLoc);
    BGSLocation * pMasterLoc;  // 0x18
};

class ExtraPackage : public BSExtraData {
public:
    ExtraPackage(TESPackage * apPack, int aiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, bool abcomplete, bool abactivated, bool abdoneonce);
    ExtraPackage();
    TESPackage * pPack;  // 0x18
    int iindex;  // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x24
    bool bActionComplete;  // 0x28
    bool bActivated;  // 0x29
    bool bDoneOnce;  // 0x2a
};

class ExtraTresPassPackage : public BSExtraData {
public:
    ExtraTresPassPackage(TrespassPackage * apPack);
    ExtraTresPassPackage();
    virtual ~ExtraTresPassPackage();
    TrespassPackage * pPack;  // 0x18
};

class ExtraPlayerCrimeList : public BSExtraData {
public:
    ExtraPlayerCrimeList(Crime * apCrime);
    ExtraPlayerCrimeList();
    virtual ~ExtraPlayerCrimeList();
    BSSimpleList<Crime *> * pCrime;  // 0x18
};

class ExtraLeveledItem : public BSExtraData {
public:
    ExtraLeveledItem(unsigned int aiLevItemFormID);
    ExtraLeveledItem();
    unsigned int iLevItemFormID;  // 0x18
};

class ExtraOutfitItem : public BSExtraData {
public:
    ExtraOutfitItem(unsigned int aiID);
    ExtraOutfitItem();
    unsigned int iID;  // 0x18
};

class ExtraPersistentCell : public BSExtraData {
public:
    ExtraPersistentCell(TESObjectCELL * apCell);
    ExtraPersistentCell();
    virtual ~ExtraPersistentCell();
    TESObjectCELL * pPersistentCell;  // 0x18
};

class ExtraRagDollData : public BSExtraData {
public:
    ExtraRagDollData();
    virtual ~ExtraRagDollData();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    RagDollData * pRagDollData;  // 0x18
};

class ExtraEncounterZone : public BSExtraData {
public:
    ExtraEncounterZone();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSEncounterZone * pZone;  // 0x18
};

struct MarkerUsedData {
    MarkerUsedData(unsigned int auiMarkerIndex, Actor * apActor, float afSeconds);
    MarkerUsedData();
    static const float fNeverExpire;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorinMarker;  // 0x0
    unsigned int uiMarkerId;  // 0x4
    AITimeStamp Expiration;  // 0x8
};

class ExtraUsedMarkers : public BSExtraData {
public:
    ExtraUsedMarkers();
    bool HasUsedMarker() const;
    bool GetMarkerUsed(unsigned int auiMarkerIndex) const;
    void SetMarkerUsed(unsigned int auiMarkerIndex, Actor & arActor, bool abVal);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int auiMarkerIndex) const;
private:
    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;  // 0x18
};

class ExtraReservedMarkers : public BSExtraData {
public:
    ExtraReservedMarkers();
    bool GetMarkerReserved(unsigned int auiMarkerIndex) const;
    void SetMarkerReserved(unsigned int auiMarkerIndex, Actor * apActor, bool abVal);
    bool IsMarkerReserved(unsigned int auiMarkerIndex) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerReserver(unsigned int auiMarkerIndex) const;
private:
    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> ReservedMarkerArray;  // 0x18
};

struct RunOncePackage {
    TESPackage * pPackage;  // 0x0
    char cday;  // 0x8
};

class ExtraRunOncePacks : public BSExtraData {
public:
    ExtraRunOncePacks();
    virtual ~ExtraRunOncePacks();
    void AddRunOncePack(TESPackage * apPack, char acDay);
    BSSimpleList<RunOncePackage *> * pPackageList;  // 0x18
};

class ExtraDistantData : public BSExtraData {
public:
    ExtraDistantData(const NiPoint3 & aNormal);
    ExtraDistantData();
    void UpdateFromLand(TESObjectLAND * apLand, const NiPoint3 & aCoord);
    NiPoint3 LandNormal;  // 0x18
};

struct EnableStateParentFileData {
    unsigned int iParentID;  // 0x0
    unsigned char cFlags;  // 0x4
};

class ExtraEnableStateParent : public BSExtraData {
public:
    ExtraEnableStateParent();
    bool IsInverse();
    void SetInverse(bool abVal);
    bool ShouldPopIn();
    void SetPopIn(bool abVal);
    bool ShouldPopOut();
    void SetPopOut(bool abVal);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned char cFlags;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hParent;  // 0x1c
};

class ExtraEnableStateChildren : public BSExtraData {
public:
    ExtraEnableStateChildren();
    virtual ~ExtraEnableStateChildren();
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ChildList;  // 0x18
};

class ExtraAttachRef : public BSExtraData {
public:
    ExtraAttachRef();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttachRef;  // 0x18
};

class ExtraAttachRefChildren : public BSExtraData {
public:
    ExtraAttachRefChildren();
    NiTransform InitTransform;  // 0x20
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ChildList;  // 0x60
};

class ExtraRandomTeleportMarker : public BSExtraData {
public:
    ExtraRandomTeleportMarker();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESObjectREFR * pMarker;  // 0x18
};

class ExtraAshPileRef : public BSExtraData {
public:
    ExtraAshPileRef();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAshPileRef;  // 0x18
};

class ExtraLocationRefType : public BSExtraData {
public:
    ExtraLocationRefType();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> LocRefTypeA;  // 0x18
};

class ExtraLeveledItemBase : public BSExtraData {
public:
    ExtraLeveledItemBase();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESLevItem * pLevItem;  // 0x18
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        typedef BSUInt128 LargeInt;
        LinkedRef(BGSKeyword * apKeyword, TESObjectREFR * apREFR);
        LinkedRef();
        bool operator>(const ExtraLinkedRef::LinkedRef & arRight) const;
        bool operator==(const ExtraLinkedRef::LinkedRef & arRight) const;
        bool IsTransient() const;
        BGSKeyword * pKeyword;  // 0x0
        TESObjectREFR * pREFR;  // 0x8
    };
    ExtraLinkedRef();
    bool IsEmpty() const;
    TESObjectREFR * GetLinkedRef(BGSKeyword * apKey, bool abWarn) const;
    bool HasLinkedRef(BGSKeyword * apKey) const;
    void SetLinkedRef(BGSKeyword * apKey, TESObjectREFR * apRef, bool aIsFormID);
    void InitItem(TESForm *);
    bool QTransientRefs() const;
    void SetTransientRefs(bool abVal);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static bool IsTransientLinkedRefKeyword(const BGSKeyword * apKeyword);
protected:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    TESObjectREFR * GetReferenceFromData(const ExtraLinkedRef::LinkedRef & arData, bool abWarn) const;
    BSTSmallArray<ExtraLinkedRef::LinkedRef, 1> LinkedRefsA;  // 0x18
    bool bTransientRefs;  // 0x38
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    struct LinkedRefChild {
        LinkedRefChild(BGSKeyword * apKeyword, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR);
        LinkedRefChild();
        bool operator==(const ExtraLinkedRefChildren::LinkedRefChild & arRight) const;
        BGSKeyword * pKeyword;  // 0x0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hREFR;  // 0x8
    };
    ExtraLinkedRefChildren();
    virtual ~ExtraLinkedRefChildren();
    BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild, 1> LinkedChildrenA;  // 0x18
};

class ExtraPowerLinks : public BSExtraData {
public:
    struct Element {
        Element(const ExtraPowerLinks::Element & arElement);
        Element(unsigned int aFormID, unsigned int aLinkType);
        Element();
        unsigned int FormID;  // 0x0
        unsigned int LinkType;  // 0x4
    };
    ExtraPowerLinks();
    void Load(TESFile * apFile);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator> PowerLinksA;  // 0x18
};

struct REF_ACTIVATE_DATA {
    REF_ACTIVATE_DATA();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;  // 0x0
    float fActivateDelay;  // 0x4
};

class ExtraActivateRef : public BSExtraData {
public:
    enum ACTIVATE_FLAGS {
        PARENT_ONLY = 1,
    };
    ExtraActivateRef();
    virtual ~ExtraActivateRef();
    void Copy(BSExtraData * apCopy);
    const REF_ACTIVATE_DATA * GetData(TESObjectREFR * apRef) const;
    REF_ACTIVATE_DATA * GetData(TESObjectREFR * apRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned char cActivateFlags;  // 0x18
    BSSimpleList<REF_ACTIVATE_DATA *> ParentList;  // 0x20
};

class ExtraActivateRefChildren : public BSExtraData {
public:
    ExtraActivateRefChildren();
    virtual ~ExtraActivateRefChildren();
    BSSimpleList<REF_ACTIVATE_DATA *> ChildList;  // 0x18
    float fActivateChildrenTimer;  // 0x28
};

class ExtraReflectedRefs : public BSExtraData {
public:
    ExtraReflectedRefs();
    void InitItem(TESForm *);
    void Copy(BSExtraData * apCopy);
    void ClearReferenceData();
    REF_REFLECTED_DATA * GetRefData(TESObjectREFR *);
    void RemoveReference(TESObjectREFR * apRef);
    void AddReference(TESObjectREFR * apRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RefList;  // 0x18
};

class ExtraReflectorRefs : public BSExtraData {
public:
    ExtraReflectorRefs();
    void InitItem(TESForm * apOwner);
    void Copy(BSExtraData * apCopy);
    void ClearReferenceData();
    REF_REFLECTOR_DATA * GetRefData(TESObjectREFR *);
    void RemoveReference(TESObjectREFR * apRef);
    void AddReference(TESObjectREFR * apRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RefList;  // 0x18
};

class ExtraWaterLightRefs : public BSExtraData {
public:
    ExtraWaterLightRefs();
    virtual ~ExtraWaterLightRefs();
    void InitItem(TESForm *);
    void Copy(BSExtraData * apCopy);
    void ClearReferenceData();
    void RemoveReference(TESObjectREFR * apRef);
    void AddReference(TESObjectREFR * apRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSSimpleList<TESObjectREFR *> RefList;  // 0x18
};

class ExtraLitWaterRefs : public BSExtraData {
public:
    ExtraLitWaterRefs();
    virtual ~ExtraLitWaterRefs();
    void InitItem(TESForm * apOwner);
    void Copy(BSExtraData * apCopy);
    void ClearReferenceData();
    void RemoveReference(TESObjectREFR * apRef);
    void AddReference(TESObjectREFR * apRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSSimpleList<TESObjectREFR *> RefList;  // 0x18
};

class ExtraLevCreaModifier : public BSExtraData {
public:
    ExtraLevCreaModifier();
    float GetMultiplier() const;
    static float GetMultiplier(LEV_CREA_MODIFIER aeModifier);
    LeveledListAllBelowForce GetAllBelowForce() const;
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    LEV_CREA_MODIFIER eModifier;  // 0x18
};

class ExtraPoison : public BSExtraData {
public:
    ExtraPoison(AlchemyItem * apPoison, unsigned int auiCount);
    ExtraPoison();
    virtual ~ExtraPoison();
    AlchemyItem * QPoison();
    void SetPoison(AlchemyItem * apItem);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned int uiCount;  // 0x18
protected:
    AlchemyItem * pPoison;  // 0x20
};

class ExtraEnchantment : public BSExtraData {
public:
    ExtraEnchantment(EnchantmentItem * apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip);
    ExtraEnchantment();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned short usCharge;  // 0x18
    bool bRemoveOnUnequip;  // 0x1a
    EnchantmentItem * pEnchantment;  // 0x20
};

class ExtraLastFinishedSequence : public BSExtraData {
public:
    ExtraLastFinishedSequence(const char * apSequenceName);
    virtual ~ExtraLastFinishedSequence();
    void ReplaceSequenceName(const char * apSequenceName);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSFixedString LastSequenceName;  // 0x18
};

class ExtraSpawnContainer : public BSExtraData {
public:
    ExtraSpawnContainer();
    virtual ~ExtraSpawnContainer();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;  // 0x18
};

class ExtraAcousticParent : public BSExtraData {
public:
    ExtraAcousticParent();
    virtual ~ExtraAcousticParent();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ParentSpace;  // 0x18
};

class ExtraEmittanceSource : public BSExtraData {
public:
    ExtraEmittanceSource();
    virtual ~ExtraEmittanceSource();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESForm * pSource;  // 0x18
};

class ExtraMultiBoundData : public BSExtraData {
public:
    ExtraMultiBoundData();
    virtual ~ExtraMultiBoundData();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    MultiBoundMarkerData * pBound;  // 0x18
};

class ExtraMultiBoundRef : public BSExtraData {
public:
    ExtraMultiBoundRef();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESObjectREFR * pBoundRef;  // 0x18
};

class ExtraMultiBound : public BSExtraData {
    ExtraMultiBound(const ExtraMultiBound &);
public:
    ExtraMultiBound();
    virtual ~ExtraMultiBound();
private:
    ExtraMultiBound & operator=(const ExtraMultiBound &);
public:
    NiPointer<BSMultiBound> spBound;  // 0x18
};

class ExtraPortal : public BSExtraData {
public:
    ExtraPortal();
    NiPointer<BSPortal> spPortal;  // 0x18
};

class ExtraRoom : public BSExtraData {
    ExtraRoom(const ExtraRoom &);
public:
    ExtraRoom();
    virtual ~ExtraRoom();
private:
    ExtraRoom & operator=(const ExtraRoom &);
public:
    NiPointer<BSMultiBoundRoom> spRoom;  // 0x18
};

struct OCCLUSION_PLANE_DATA {
    void Copy(OCCLUSION_PLANE_DATA *);
    NiPoint2 rHalfExtents;  // 0x0
    NiPoint3 rCenter;  // 0x8
    NiPoint3 rAxis;  // 0x14
    float fAngle;  // 0x20
};

class ExtraOcclusionShape : public BSExtraData {
public:
    ExtraOcclusionShape();
    NiPointer<BSOcclusionShape> spShape;  // 0x18
};

class ExtraItemDropper : public BSExtraData {
public:
    ExtraItemDropper();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDropper;  // 0x18
};

class ExtraDroppedItemList : public BSExtraData {
public:
    ExtraDroppedItemList();
    virtual ~ExtraDroppedItemList();
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > DroppedItemList;  // 0x18
};

class ExtraSavedAnimation : public BSExtraData {
public:
    ExtraSavedAnimation();
    virtual ~ExtraSavedAnimation();
    void DeleteBuffer();
    BGSLoadGameSubBuffer AnimationBuffer;  // 0x18
};

class ExtraSavedHavokData : public BSExtraData {
public:
    ExtraSavedHavokData();
    virtual ~ExtraSavedHavokData();
    void DeleteBuffer();
    BGSLoadGameSubBuffer HavokBuffer;  // 0x18
};

class ExtraFriendHits : public BSExtraData {
public:
    ExtraFriendHits();
    void AddHit();
    int GetHitCount();
    void RemoveOldHits();
    BSTArray<AITimeStamp, BSTArrayHeapAllocator> Hits;  // 0x18
};

class ExtraHeadingTarget : public BSExtraData {
public:
    ExtraHeadingTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    ExtraHeadingTarget();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTarget() const;
protected:
    void SetTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
};

class ExtraRefractionProperty : public BSExtraData {
public:
    ExtraRefractionProperty(float afRefractionPower);
    float fRefractionPower;  // 0x18
};

class ExtraStartingWorldOrCell : public BSExtraData {
public:
    ExtraStartingWorldOrCell();
    TESForm * pStartingWorldOrCell;  // 0x18
};

class ExtraEditorRef3DData : public BSExtraData {
public:
    ExtraEditorRef3DData();
    virtual ~ExtraEditorRef3DData();
    NiPointer<NiAVObject> m_spData3D;  // 0x18
    NiPointer<BSLines> m_spDataBound;  // 0x20
};

class ExtraEditorRefMoveData : public BSExtraData {
public:
    ExtraEditorRefMoveData(TESObjectREFR * apRef);
    NiPoint3 realAngle;  // 0x18
    NiPoint3 realLocation;  // 0x24
    NiPoint3 oldLocation;  // 0x30
};

class ExtraHasNoRumors : public BSExtraData {
public:
    ExtraHasNoRumors(bool abVal);
    ExtraHasNoRumors();
    bool bNoRumors;  // 0x18
};

class ExtraSound : public BSExtraData {
public:
    ExtraSound(BSSoundHandle apSound);
    virtual ~ExtraSound();
    BSSoundHandle pHandle;  // 0x18
};

struct BGSAwakeSoundData {
    enum State {
        ASD_PLAYING,
        ASD_PAUSED,
        ASD_STOPPED,
        ASD_COUNT,
    };
    BGSAwakeSoundData();
    bool ShouldSave() const;
    bool IsDefault() const;
    BSSoundHandle hSound;  // 0x0
    unsigned int uiSoundFormID;  // 0x8
    float fVolume;  // 0xc
    BGSAwakeSoundData::State eState;  // 0x10
};

class ExtraCreatureAwakeSound : public BSExtraData {
    ExtraCreatureAwakeSound(const ExtraCreatureAwakeSound & arData);
public:
    ExtraCreatureAwakeSound(const BGSAwakeSoundData & arData);
    ExtraCreatureAwakeSound();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    bool ShouldSaveGame();
private:
    ExtraCreatureAwakeSound & operator=(const ExtraCreatureAwakeSound &);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSAwakeSoundData Data;  // 0x18
};

class ExtraCreatureMovementSound : public BSExtraData {
public:
    ExtraCreatureMovementSound(BSSoundHandle apSound);
    BSSoundHandle pHandle;  // 0x18
};

class ExtraActivateLoopSound : public BSExtraData {
public:
    ExtraActivateLoopSound(BSSoundHandle apSound);
    virtual ~ExtraActivateLoopSound();
    BSSoundHandle pHandle;  // 0x18
};

class ExtraCanTalkToPlayer : public BSExtraData {
public:
    ExtraCanTalkToPlayer(bool abTalk);
    ExtraCanTalkToPlayer();
    void SetTalkToPlayer(bool);
    bool QTalkToPlayer() const;
protected:
    bool bTalk;  // 0x18
};

class ExtraObjectHealth : public BSExtraData {
public:
    ExtraObjectHealth(float afHealth);
    ExtraObjectHealth();
    float fHealth;  // 0x18
};

struct NAVMESH_PORTAL {
    NAVMESH_PORTAL(const NAVMESH_PORTAL & aPortal);
    NAVMESH_PORTAL(NavMesh * apNavMesh, unsigned short aiTriIndex);
    NAVMESH_PORTAL();
    union {
        unsigned int NavMeshID;  // 0x0
        NavMesh * pNavMesh;  // 0x0
    };
    unsigned short iTriIndex;  // 0x8
};

class ExtraNavMeshPortal : public BSExtraData {
public:
    ExtraNavMeshPortal(NAVMESH_PORTAL apPortal);
    ExtraNavMeshPortal(NavMesh * apNavMesh, unsigned short aiTriIndex);
    ExtraNavMeshPortal();
    NAVMESH_PORTAL Portal;  // 0x18
};

class ExtraModelSwap : public BSExtraData {
public:
    ExtraModelSwap(TESModel * apModelSwap, TESForm * apModelSwapForm);
    ExtraModelSwap();
    TESModel * pModelSwap;  // 0x18
    TESForm * pModelSwapForm;  // 0x20
};

class ExtraRadius : public BSExtraData {
public:
    ExtraRadius(float afRadius);
    ExtraRadius();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    float fRadius;  // 0x18
};

class ExtraFactionChanges : public BSExtraData {
public:
    ExtraFactionChanges(const ExtraFactionChanges & arOther);
    ExtraFactionChanges();
    virtual ~ExtraFactionChanges();
    void ExpelFromFaction(TESFaction * apFaction);
    void AddToFaction(TESFaction * apFaction, int aiRank);
    bool SetFactionRank(TESFaction * apFaction, int aiRank);
    bool GetIsInFaction(const TESFaction * apFaction) const;
    bool GetIsExpelled(const TESFaction * apFaction) const;
    bool GetFactionRank(const TESFaction * apFaction, int & ariRank) const;
    int GetFactionRank(const TESFaction *) const;
    void ExpelFromAllFactions(TESActorBase * apActorBase);
    TESFaction * QCrimeFaction() const;
    void SetCrimeFaction(TESFaction * apFaction);
    void ClearCrimeFaction();
    bool IsCrimeFactionCleared() const;
    void AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> & arOther);
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> & QFactionChanges();
    const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> & QFactionChanges() const;
    bool bRemoveCrimeFaction;  // 0x18
private:
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;  // 0x20
    TESFaction * pCrimeFaction;  // 0x38
};

class ExtraActorCause : public BSExtraData {
public:
    ExtraActorCause();
    virtual ~ExtraActorCause();
    void SetActorCause(ActorCause * apCause);
    ActorCause * GetActorCause();
    NiPointer<ActorCause> spActorCause;  // 0x18
};

class ExtraAmmo : public BSExtraData {
public:
    ExtraAmmo(unsigned int auiCount);
    ExtraAmmo();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned int uiCount;  // 0x18
};

enum RADIO_RANGE_TYPE {
    RADIO_RANGE_RADIUS,
    RADIO_RANGE_EVERYWHERE,
    RADIO_RANGE_WORLDSPACE,
    RADIO_RANGE_LINKEDINT,
    RADIO_RANGE_CURRENT_CELL,
    RADIO_RANGE_COUNT,
};

struct RADIO_DATA {
    RADIO_DATA();
    void Copy(RADIO_DATA * apCopy);
    float fRadioStation;  // 0x0
    float fMinWeakSignalRange;  // 0x4
    float fMaxWeakSignalRange;  // 0x8
    bool bIgnoreDistanceCheck;  // 0xc
};

class ExtraRadioData : public BSExtraData {
public:
    ExtraRadioData();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    RADIO_DATA Data;  // 0x18
};

class ExtraCombatStyle : public BSExtraData {
public:
    ExtraCombatStyle(TESCombatStyle * apCombatStyle);
    ExtraCombatStyle();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESCombatStyle * pCombatStyle;  // 0x18
};

class ExtraPrimitive : public BSExtraData {
public:
    ExtraPrimitive(BGSPrimitive * apPrimitive);
    ExtraPrimitive();
    virtual ~ExtraPrimitive();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSPrimitive * pPrimitive;  // 0x18
};

class ExtraPatrolRefData : public BSExtraData {
public:
    ExtraPatrolRefData(PatrolRefData *);
    ExtraPatrolRefData();
    virtual ~ExtraPatrolRefData();
    void Clear();
    void SetPatrolRefData(PatrolRefData * apPatrolRefData);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    PatrolRefData * pPatrolData;  // 0x18
};

class ExtraPatrolRefInUseData : public BSExtraData {
    ExtraPatrolRefInUseData();
public:
    ExtraPatrolRefInUseData(TESObjectREFR * apUser);
    virtual ~ExtraPatrolRefInUseData();
    bool GetCanBeUsedBy(const TESObjectREFR * apPotentialUser);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned int User;  // 0x18
};

enum LINKED_PLANE_EDGE {
    LINKED_PLANE_X_NEG,
    LINKED_PLANE_X_POS,
    LINKED_PLANE_Z_NEG,
    LINKED_PLANE_Z_POS,
    LINKED_PLANE_COUNT,
};

class OcclusionPlaneLinkedRefData {
public:
    OcclusionPlaneLinkedRefData();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedRefs[4];  // 0x0
};

class ExtraOcclusionPlaneRefData : public BSExtraData {
public:
    ExtraOcclusionPlaneRefData(OcclusionPlaneLinkedRefData *);
    ExtraOcclusionPlaneRefData();
    virtual ~ExtraOcclusionPlaneRefData();
    void Clear();
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData * apData);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    OcclusionPlaneLinkedRefData * pData;  // 0x18
};

class PortalLinkedRefData {
public:
    PortalLinkedRefData();
    static const unsigned int LinkedRefCountC;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedRefs[2];  // 0x0
};

class ExtraPortalRefData : public BSExtraData {
public:
    ExtraPortalRefData(PortalLinkedRefData *);
    ExtraPortalRefData();
    virtual ~ExtraPortalRefData();
    void Clear();
    void SetPortalLinkedRefData(PortalLinkedRefData * apData);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    PortalLinkedRefData * pData;  // 0x18
};

class RoomRefData {
public:
    RoomRefData();
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > PortalList;  // 0x0
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > RoomList;  // 0x10
    unsigned char cMaster;  // 0x20
    BGSLightingTemplate * pLightingTemplate;  // 0x28
    TESImageSpace * pImageSpace;  // 0x30
};

class ExtraRoomRefData : public BSExtraData {
public:
    ExtraRoomRefData(RoomRefData * apData);
    ExtraRoomRefData();
    virtual ~ExtraRoomRefData();
    void Clear();
    void SetRoomLinkedRefData(RoomRefData * apData);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    RoomRefData * pData;  // 0x18
};

class ExtraPackageData : public BSExtraData {
public:
    ExtraPackageData(ActorPackageData * apData);
    ExtraPackageData();
    virtual ~ExtraPackageData();
    ActorPackageData * pActorPackageData;  // 0x18
};

class CollisionData {
public:
    CollisionData(COL_LAYER);
    CollisionData();
    COL_LAYER QLayer();
    void SetLayer(COL_LAYER aeLayer);
protected:
    COL_LAYER eLayer;  // 0x0
};

class ExtraCollisionData : public BSExtraData {
public:
    ExtraCollisionData(CollisionData * apData);
    ExtraCollisionData();
    virtual ~ExtraCollisionData();
    void SetCollisionData(CollisionData * apCollisionData);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    CollisionData * pCollisionData;  // 0x18
};

class ExtraGuardedRefData : public BSExtraData {
public:
    struct GuardInfo {
        bool operator==(const ExtraGuardedRefData::GuardInfo & arThat) const;
        void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
        void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
        unsigned int GuardFormID;  // 0x0
        __int64 iGuardActiveTimeStamp;  // 0x8
        bool bOldStyleGuardPackage;  // 0x10
    };
    ExtraGuardedRefData();
    virtual ~ExtraGuardedRefData();
    void AddGuard(Actor * apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);
    void RemoveGuard(Actor * apActor);
    bool IsEmpty() const;
    void NotifyGuardsAboutActivation(TESObjectREFR * apObject, TESObjectREFR * apActionRef);
protected:
    static bool FindGuardByFormIDFunc(const ExtraGuardedRefData::GuardInfo & arGuardArrayEntry, const unsigned int & arGuardFormID);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
protected:
    BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator> Guards;  // 0x18
};

class SayOnceTopicInfos {
public:
    SayOnceTopicInfos(TESTopicInfo *, int, float);
    SayOnceTopicInfos();
    TESTopicInfo * pInfo;  // 0x0
    int iDateStamp;  // 0x8
    float fHourStamp;  // 0xc
};

class ExtraSayTopicInfoOnceADay : public BSExtraData {
public:
    ExtraSayTopicInfoOnceADay(SayOnceTopicInfos * apInfo);
    ExtraSayTopicInfoOnceADay();
    virtual ~ExtraSayTopicInfoOnceADay();
    BSSimpleList<SayOnceTopicInfos *> * pListofSaidOnceTopicInfos;  // 0x18
};

class ExtraSayToTopicInfo : public BSExtraData {
public:
    ExtraSayToTopicInfo(DialogueItem * apItem, const BGSSoundOutput * apOutput, const BGSSoundCategory * apCategory);
    ExtraSayToTopicInfo();
    virtual ~ExtraSayToTopicInfo();
    void SetTopic(TESTopic * apTopic);
    void SetVoiceDone(bool abDone);
    void SetDialogueItem(DialogueItem *);
    void SetSoundID(unsigned int aiId);
    void SetSoundHandle(const BSSoundHandle &);
    void SetLipHandle(const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > &);
    TESTopic * pTopic;  // 0x18
    DialogueItem * pItem;  // 0x20
    BGSDialogueBranch * pExclusiveBranch;  // 0x28
    BSSoundHandle SoundHandle;  // 0x30
    const BGSSoundOutput * pSoundOutput;  // 0x38
    const BGSSoundCategory * pCategory;  // 0x40
    float fVoiceTimer;  // 0x48
    float fVoiceLengthTotal;  // 0x4c
    bool bVoicePaused;  // 0x50
    bool bVoiceDone;  // 0x51
    unsigned int SoundID;  // 0x54
    NiControllerSequence * pTalkingSequence;  // 0x58
    BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipFile;  // 0x60
};

class ExtraIgnoredBySandbox : public BSExtraData {
public:
    ExtraIgnoredBySandbox();
};

struct ExtraFollowerSwimBreadcrumb {
    ExtraFollowerSwimBreadcrumb();
    ~ExtraFollowerSwimBreadcrumb();
    NiPoint3 StartLocation;  // 0x0
    unsigned int StartNavMeshID;  // 0xc
    NiPoint3 EndLocation;  // 0x10
    unsigned int EndNavMeshID;  // 0x1c
    bool bEnteringWater;  // 0x20
};

class ExtraFollowerSwimBreadcrumbs : public BSExtraData {
public:
    ExtraFollowerSwimBreadcrumbs();
    virtual ~ExtraFollowerSwimBreadcrumbs();
    bool UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID);
    const ExtraFollowerSwimBreadcrumb * GetFirstCrumb();
    void RemoveFirstCrumb();
private:
    void AddCrumb(ExtraFollowerSwimBreadcrumb &);
    BREADCRUMB_STATE eLeaderState;  // 0x18
    NiPoint3 LeaderLocation;  // 0x1c
    unsigned int LeaderNavMeshID;  // 0x28
    BSSimpleList<ExtraFollowerSwimBreadcrumb *> CrumbList;  // 0x30
};

struct BGSRefAliasInstanceData {
    BGSRefAliasInstanceData(TESQuest * apQuest, const BGSRefAlias * apAlias, const BSTArray<TESPackage *, BSTArrayHeapAllocator> * apInstancePackagesA);
    BGSRefAliasInstanceData();
    ~BGSRefAliasInstanceData();
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    TESQuest * pQuest;  // 0x0
    const BGSRefAlias * pAlias;  // 0x8
    const BSTArray<TESPackage *, BSTArrayHeapAllocator> * pInstancedPackagesA;  // 0x10
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    ExtraAliasInstanceArray();
    virtual ~ExtraAliasInstanceArray();
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> & QAliasArray();
    void AddAlias(TESQuest * apQuest, const BGSRefAlias * apAlias, const BSTArray<TESPackage *, BSTArrayHeapAllocator> * apPackArrayA);
    void RemoveAlias(const BGSRefAlias * apAlias);
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor & arkFunctor);
    bool IsEmpty() const;
    TESPackage * FindCurrentPackage(Actor * apActor);
    TESPackage * FindSpectatorOverrideInteruptPackage(Actor * apActor);
    TESPackage * FindCorpseOverrideInteruptPackage(Actor * apActor);
    TESPackage * FindGuardWarnOverrideInteruptPackage(Actor * apActor);
    TESPackage * FindEnterCombatOverrideInteruptPackage(Actor * apActor);
    void PrinttoDebugtxtPackageList(IDebugText * apDebugText);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR * apRef);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    bool HasKeyWord(const BGSKeyword * apKeyword) const;
    bool HasQuestObject() const;
    bool HasNonStartsEnabledAlias() const;
    bool IsEssential() const;
    bool IsProtected() const;
    unsigned int GetAliasID(TESQuest * apQuest) const;
private:
    static int PrioritySortFunc(const BGSRefAliasInstanceData & arAlias1, const BGSRefAliasInstanceData & arAlias2);
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;  // 0x18
    BSReadWriteLock AliasArrayLock;  // 0x30
};

class ExtraPromotedRef : public BSExtraData {
public:
    ExtraPromotedRef();
    bool IsOwner(TESForm * apOwner) const;
    void AddOwner(TESForm * apOwner);
    void RemoveOwner(TESForm * apOwner);
    unsigned int QOwnerCount();
protected:
    static BSSpinLock Lock;
    BSTArray<TESForm *, BSTArrayHeapAllocator> PromotedRefOwners;  // 0x18
};

class ExtraLargeRefOwnerCells : public BSExtraData {
public:
    ExtraLargeRefOwnerCells();
    void AddOwner(TESForm * apOwner);
    void RemoveOwner(TESForm * apOwner);
    bool IsEmpty() const;
protected:
    static BSSpinLock Lock;
    BSTArray<TESForm *, BSTArrayHeapAllocator> OwnerCellsA;  // 0x18
};

class ExtraAnimationSequencer : public BSExtraData {
public:
    ExtraAnimationSequencer();
    virtual ~ExtraAnimationSequencer();
    BGSAnimationSequencer * QSequencer();
protected:
    BGSAnimationSequencer * pSequencer;  // 0x18
};

struct ExtraLightDataStruct {
    ExtraLightDataStruct(float, float, float, float, float, float);
    ExtraLightDataStruct();
    bool IsDefault() const;
    static float fDefaultFOV;
    static float fDefaultFade;
    static float fDefaultEndDistanceCap;
    static float fDefaultShadowDepthBias;
    static float fDefaultSpotNearClip;
    static float fDefaultVolumetricLightIntensity;
    float fFOV;  // 0x0
    float fFade;  // 0x4
    float fEndDistanceCap;  // 0x8
    float fShadowDepthBias;  // 0xc
    float fSpotNearClip;  // 0x10
    float fVolumetricLightIntensity;  // 0x14
};

class ExtraLightData : public BSExtraData {
public:
    ExtraLightData(float, float, float, float, float, float);
    ExtraLightData();
    bool IsDefault() const;
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    ExtraLightDataStruct Data;  // 0x18
};

class ExtraSceneData : public BSExtraData {
public:
    ExtraSceneData(BGSScene * apScene);
    ExtraSceneData();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSScene * pScene;  // 0x18
};

class ExtraBadPosition : public BSExtraData {
public:
    ExtraBadPosition();
};

class ExtraHeadTrackingWeight : public BSExtraData {
public:
    ExtraHeadTrackingWeight();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    float fWeight;  // 0x18
};

class ExtraFavorCost : public BSExtraData {
public:
    ExtraFavorCost();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    float fCost;  // 0x18
};

class ExtraMissingRefIDs : public BSExtraData {
public:
    struct ActivateParentID {
        ActivateParentID(unsigned int auiID, float afDelay);
        ActivateParentID();
        bool operator>(const ExtraMissingRefIDs::ActivateParentID &) const;
        bool operator==(const ExtraMissingRefIDs::ActivateParentID &) const;
        unsigned int uiRefID;  // 0x0
        float fActivateDelay;  // 0x4
    };
    ExtraMissingRefIDs();
    void AddActivateParentData(unsigned int auiID, float afDelay);
    bool GetActivateParentData(unsigned int auiSearchID, float & arfOutDelay) const;
    void SetEnableParentID(unsigned int auiID);
    TESObjectREFR * GetEnableParentRef() const;
    void SetAttachRefID(unsigned int auiID);
    TESObjectREFR * GetAttachRef() const;
    BSTSmallArray<ExtraMissingRefIDs::ActivateParentID, 1> ActivateParentA;  // 0x18
    unsigned int uiEnableParentID;  // 0x30
    unsigned int uiAttachRefID;  // 0x34
};

class ExtraModRank : public BSExtraData {
public:
    ExtraModRank();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned int uiRank;  // 0x18
};

class ExtraTextDisplayData : public BSExtraData {
public:
    enum TextDisplayFlags {
        PLAYER_RENAMED = 1,
    };
    enum DisplayDataType {
        TYPE_UNINITIALIZED = -1,
        TYPE_CUSTOM_NAME = -2,
    };
    ExtraTextDisplayData();
    ExtraTextDisplayData(BGSMessage * apMessage, TESQuest * apQuest, unsigned int auiInstance);
    static void ParseDisplayName(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString, const BGSMessage & arDisplayName, const TESBoundObject * apBaseObject, const TESQuest * apOwnerQuest, unsigned int auiOwnerInstance);
    const BSFixedStringCS & GetDisplayName(TESBoundObject * apBaseObject);
    void ClearCachedName();
    void SetCustomName(ExtraTextDisplayData & apName);
    void SetCustomName(const char * apName);
    bool QCustomName() const;
    bool QCanHaveCustomName() const;
    void ReplaceTagsInString(BSStringT<char, -1, DynamicMemoryManagementPol> & arInOutString) const;
    void SetTextPair(const BSFixedString & arString, TESForm * apForm);
    const TESForm * GetTextPairValue(const BSFixedString & arString) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
protected:
    void BuildDisplayName(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString, TESBoundObject * apBaseObject) const;
    void StripCustomNameSuffix();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSFixedStringCS DisplayName;  // 0x18
    BGSMessage * pDisplayNameText;  // 0x20
    TESQuest * pOwnerQuest;  // 0x28
    unsigned int uiOwnerInstance;  // 0x30
protected:
    BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator> * pTextPairA;  // 0x38
    unsigned short usCustomNameLength;  // 0x40
};

class ExtraAttachedArrows3D : public BSExtraData {
public:
    class DataItem {
    public:
        DataItem();
        void Clear();
        bool operator==(const ExtraAttachedArrows3D::DataItem & arCompare) const;
        bool ReplaceWith(NiAVObject * apNew3D, BGSProjectile * apSource);
        bool ReplaceWithNULL();
        bool IsExpired() const;
        bool IsVisible() const;
        bool IsFadingOut() const;
        unsigned __int64 GetClockTicksElapsed() const;
        void FadeOut();
        void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
        void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
        void FinishLoadGame(NiAVObject * ap3DRoot);
        bool GetTreeIndex(NiAVObject * ap3DRoot, unsigned short & arusIndex) const;
    private:
        NiPointer<NiAVObject> spArrow3D;  // 0x0
        unsigned __int64 uiTimeStamp;  // 0x8
        BGSProjectile * pSource;  // 0x10
    };
private:
    ExtraAttachedArrows3D();
public:
    ExtraAttachedArrows3D(unsigned int auiMaxSize);
    virtual ~ExtraAttachedArrows3D();
    void Add(NiAVObject * ap3D, BGSProjectile * apSource);
    void Update(bool abFade);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(NiAVObject * ap3DRoot);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator> DataArray;  // 0x18
    unsigned short usNextStorage;  // 0x30
    unsigned short usOldestStorage;  // 0x32
};

class ExtraAlphaCutoff : public BSExtraData {
public:
    ExtraAlphaCutoff();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned char ucCutoff;  // 0x18
    unsigned char ucOriginalCutoff;  // 0x19
};

class ExtraHorse : public BSExtraData {
public:
    ExtraHorse(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHorse);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHorseRef;  // 0x18
};

class ExtraForcedTarget : public BSExtraData {
public:
    ExtraForcedTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    ExtraForcedTarget();
    virtual ~ExtraForcedTarget();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
};

class ExtraForcedLandingMarker : public BSExtraData {
public:
    ExtraForcedLandingMarker(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahLandingMarker);
    ExtraForcedLandingMarker();
    virtual ~ExtraForcedLandingMarker();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingMarker;  // 0x18
};

class ExtraUniqueID : public BSExtraData {
public:
    ExtraUniqueID();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    unsigned short usUniqueID;  // 0x18
    unsigned int uiBaseID;  // 0x1c
};

class ExtraFlags : public BSExtraData {
public:
    ExtraFlags();
    void SetFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
    bool QFlag(EXTRA_FLAGS_ENUM aeFlag) const;
    bool QAnyFlagsSet() const;
    void Copy(const ExtraFlags & arCopy);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
private:
    unsigned int uiFlags;  // 0x18
};

class ExtraRefrPath : public BSExtraData {
public:
    enum PATH_TYPE {
        TRANSLATION,
        SPLINE,
    };
    ExtraRefrPath();
    void SetupTranslation(const NiPoint3 & arStartPos, const NiPoint3 & arStartEuler, const NiPoint3 & arGoalPos, const NiPoint3 & arGoalEuler, float afSpeed, float afMaxRotSpeed);
    void SetupSpline(const NiPoint3 & arStartPos, const NiPoint3 & arStartEuler, const NiPoint3 & arGoalPos, const NiPoint3 & arGoalEuler, float afTangentMagnitude, float afSpeed, float afMaxRotSpeed);
    bool ComputeNextPosition(const NiPoint3 & arCurEuler, float afTime, NiPoint3 & arOutPosition, NiPoint3 & arOutEuler, bool & arbOutSendAlmostDoneEvent);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    const NiPoint3 & QStartPos() const;
    const NiPoint3 & QGoalPos() const;
    const NiPoint3 & QStartEuler() const;
    const NiPoint3 & QGoalEuler() const;
private:
    NiPoint3 StartPos;  // 0x18
    NiPoint3 StartTangent;  // 0x24
    NiPoint3 StartEuler;  // 0x30
    NiPoint3 GoalPos;  // 0x3c
    NiPoint3 GoalTangent;  // 0x48
    NiPoint3 GoalEuler;  // 0x54
    float fSpeed;  // 0x60
    float fMaxRotSpeed;  // 0x64
    float fCurrentParameter;  // 0x68
    ExtraRefrPath::PATH_TYPE eType;  // 0x6c
};

class ExtraDecalGroup : public BSExtraData {
public:
    ExtraDecalGroup();
    virtual ~ExtraDecalGroup();
    BGSDecalGroup * pDecalGroup;  // 0x18
};

class ExtraCellWaterEnvMap : public BSExtraData {
public:
    ExtraCellWaterEnvMap();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESTexture WaterEnvMap;  // 0x18
};

struct CellGrassData {
    ~CellGrassData();
    unsigned __int64 uiGrassTypeKey;  // 0x0
    BSFixedString GrassModelKey;  // 0x8
    NiPointer<BSInstanceTriShape> pTriShape;  // 0x10
    BSTArray<unsigned int, BSTArrayHeapAllocator> HandleA;  // 0x18
};

class ExtraCellGrassData : public BSExtraData {
public:
    ExtraCellGrassData();
    BSTArray<CellGrassData *, BSTArrayHeapAllocator> GrassHandleA;  // 0x18
    NiPointer<AddCellGrassTask> spAddGrassTask;  // 0x30
};

class ExtraInteraction : public BSExtraData {
    ExtraInteraction(const ExtraInteraction & arspInteraction);
public:
    ExtraInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> & arspInteraction);
    bool ShouldSave(TESObjectREFR * apRef);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    static void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(Actor * apActor);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    ExtraInteraction & operator=(const ExtraInteraction &);
public:
    static BSSpinLock Lock;
    BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> InteractionsA;  // 0x18
};

class ExtraWaterData : public BSExtraData {
public:
    ExtraWaterData(BGSWaterCollisionManager::BGSWaterUpdateI * apWater);
    virtual ~ExtraWaterData();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> spWater;  // 0x18
    BSCurrent::ActionArray * pCurrentArray;  // 0x20
};

class ExtraWaterCurrentZoneData : public BSExtraData {
public:
    ExtraWaterCurrentZoneData();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSCurrent::Action *, BSTDefaultScatterTable> ReferenceToActionMap;  // 0x18
    BSCurrent::Action * pCellAction;  // 0x48
    TESObjectCELL * pAffectedCell;  // 0x50
    NiPoint3 kAngularVelocity;  // 0x58
    NiPoint3 kLinearVelocity;  // 0x64
};

class ExtraGroupConstraint : public BSExtraData {
public:
    ExtraGroupConstraint(int aiConstraintType, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahEntityB, const BSFixedString & arAttachNodeNameA, const BSFixedString & arAttachNodeNameB, const NiPoint3 & arConstraintOffsetA, const NiPoint3 & arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB);
    ExtraGroupConstraint();
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void FinishLoadGame(TESObjectREFR * apRef);
    void Revert(TESObjectREFR * apRef);
    void ConfigureConstraint(TESObjectREFR *, bool);
    int iConstraintType;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hEntityB;  // 0x1c
    BSFixedString AttachNodeNameA;  // 0x20
    BSFixedString AttachNodeNameB;  // 0x28
    NiPoint3 ConstraintOffsetA;  // 0x30
    NiPoint3 ConstraintOffsetB;  // 0x3c
    unsigned int uiOriginalCollisionGroupB;  // 0x48
    float fDynamicMassScaleB;  // 0x4c
};

class ExtraScriptedAnimDependence : public BSExtraData {
public:
    ExtraScriptedAnimDependence();
    virtual ~ExtraScriptedAnimDependence();
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void Revert(TESObjectREFR & arRef);
    void FinishLoadGame(TESObjectREFR & arRef);
    void AddScriptedDependentManager(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arHandle);
    bool RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arHandle);
private:
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int>, BSTArrayHeapAllocator> DependentManagerA;  // 0x18
};

class ExtraRaceData : public BSExtraData {
public:
    ExtraRaceData();
    virtual ~ExtraRaceData();
    NiPointer<QueuedFile> spPreloadedRaceData;  // 0x18
};

class ExtraMagicCaster : public BSExtraData, public MagicCaster {
public:
    ExtraMagicCaster();
    virtual ~ExtraMagicCaster();
};

class ExtraBendableSplineParams : public BSExtraData {
public:
    struct ParamData_Untilv13 {
        ParamData_Untilv13();
        static const unsigned char VersionSC;
        float fSlack;  // 0x0
        float fThickness;  // 0x4
        NiPoint3 HalfExtents;  // 0x8
    };
    struct ParamData_Untilv24 : public ExtraBendableSplineParams::ParamData_Untilv13 {
        ParamData_Untilv24();
        float fFlexibility;  // 0x14
        float fWindSensibility;  // 0x18
        bool bEndDetached;  // 0x1c
    };
    struct ParamData : public ExtraBendableSplineParams::ParamData_Untilv13 {
        ParamData();
        static const unsigned char VersionSC;
        static const unsigned char FormVersionSC;
        bool bEndDetached;  // 0x14
    };
    ExtraBendableSplineParams();
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    bool IsDefault() const;
    ExtraBendableSplineParams::ParamData Data;  // 0x18
};

class ExtraKeywords : public BSExtraData {
public:
    typedef BSTTuple<const BGSKeyword *, bool> KeywordOverride;
    ExtraKeywords();
    void AddOverride(const BGSKeyword & arKeyword, bool aKeywordAdded);
    void RemoveOverride(const BGSKeyword & arKeyword);
    bool GetOverride(const BGSKeyword & arKeyword, bool & arKeywordAdded) const;
    void ApplyOverrides(BSScrapArray<const BGSKeyword *> & arOutKeywords) const;
    bool ApplyOverrides(const BGSKeyword & arKeyword, bool aAlreadyFound) const;
    void Copy(const ExtraKeywords & arToCopy);
    unsigned int QEmpty() const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    BSTArray<BSTTuple<const BGSKeyword *, bool>, BSTArrayHeapAllocator> Overrides;  // 0x18
    BSReadWriteLock KeywordLock;  // 0x30
};

class ExtraInstanceData : public BSExtraData {
public:
    ExtraInstanceData(const TESBoundObject * apBase, TBO_InstanceData * apData);
    ExtraInstanceData();
    void Copy(const ExtraInstanceData * apCopy);
    const TESBoundObject * pBase;  // 0x18
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spData;  // 0x20
};

class ExtraMaterialSwap : public BSExtraData {
public:
    ExtraMaterialSwap();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSMaterialSwap * pSwap;  // 0x18
};

class ExtraPowerArmor : public BSExtraData {
    ExtraPowerArmor(const ExtraPowerArmor &);
public:
    ExtraPowerArmor();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(Actor &);
private:
    ExtraPowerArmor & operator=(const ExtraPowerArmor &);
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArmorFurniture;  // 0x18
    unsigned int uiArmorFurnitureCollisionGroup;  // 0x1c
    TESRace * pArmorRace;  // 0x20
    char cState;  // 0x28
    bool bAllowExit;  // 0x29
};

class ExtraPowerArmorPreload : public BSExtraData {
public:
    ExtraPowerArmorPreload();
    virtual ~ExtraPowerArmorPreload();
    NiPointer<QueuedFile> spPreloadedPowerArmorData;  // 0x18
    bool bPostProcessed;  // 0x20
};

class ExtraInputEnableLayer : public BSExtraData {
    ExtraInputEnableLayer(const ExtraInputEnableLayer &);
public:
    ExtraInputEnableLayer();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    ExtraInputEnableLayer & operator=(const ExtraInputEnableLayer &);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pLayer;  // 0x18
};

class ExtraDirectAtTarget : public BSExtraData {
    ExtraDirectAtTarget(const ExtraDirectAtTarget &);
public:
    ExtraDirectAtTarget();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    ExtraDirectAtTarget & operator=(const ExtraDirectAtTarget &);
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
};

class ExtraProjectedDecalData : public BSExtraData {
public:
    struct ProjectedDecalData {
        ProjectedDecalData();
        bool GetIsDefault() const;
        float fWidthScale;  // 0x0
        float fHeightScale;  // 0x4
    };
private:
    ExtraProjectedDecalData(const ExtraProjectedDecalData &);
public:
    ExtraProjectedDecalData();
    bool GetIsDefault() const;
private:
    ExtraProjectedDecalData & operator=(const ExtraProjectedDecalData &);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    ExtraProjectedDecalData::ProjectedDecalData Data;  // 0x18
};

class ExtraRangedDistOverride : public BSExtraData {
    ExtraRangedDistOverride(const ExtraRangedDistOverride &);
public:
    ExtraRangedDistOverride();
    bool GetIsDefault() const;
private:
    ExtraRangedDistOverride & operator=(const ExtraRangedDistOverride &);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    float fMinDistance;  // 0x18
    float fMaxDistance;  // 0x1c
};

class ExtraSoundOutputOverride : public BSExtraData {
    ExtraSoundOutputOverride(const ExtraSoundOutputOverride &);
public:
    ExtraSoundOutputOverride();
    bool GetIsDefault() const;
private:
    ExtraSoundOutputOverride & operator=(const ExtraSoundOutputOverride &);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSSoundOutput * pOutputModel;  // 0x18
};

class ExtraActivateText : public BSExtraData {
public:
    ExtraActivateText();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BGSMessage * pActivateText;  // 0x18
};

class ExtraRadioReceiver : public BSExtraData {
    ExtraRadioReceiver(const ExtraRadioReceiver & arData);
public:
    ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData & arData);
    ExtraRadioReceiver();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    ExtraRadioReceiver & operator=(const ExtraRadioReceiver &);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    TESObjectACTIDefs::RadioReceiverData Data;  // 0x18
};

class ExtraRadioRepeater : public BSExtraData {
public:
    ExtraRadioRepeater(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float, float, bool);
    ExtraRadioRepeater();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR & arRef);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TransmitterToRepeat;  // 0x18
    float InnerRadius;  // 0x1c
    float OuterRadius;  // 0x20
    bool UnlimitedRange;  // 0x24
};

class ExtraAnimSounds : public BSExtraData {
public:
    class SoundData : public BSIntrusiveRefCounted {
        SoundData(const ExtraAnimSounds::SoundData &);
    public:
        SoundData(const BSFixedString & arNodeName, unsigned int aDescriptorID);
        SoundData();
        bool operator==(const ExtraAnimSounds::SoundData & arOther) const;
        bool operator!=(const ExtraAnimSounds::SoundData & arOther) const;
    private:
        ExtraAnimSounds::SoundData & operator=(const ExtraAnimSounds::SoundData &);
    public:
        BSFixedString NodeName;  // 0x8
        unsigned int DescriptorID;  // 0x10
    };
    typedef BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount> SoundDataSmartPtr;
private:
    ExtraAnimSounds(const ExtraAnimSounds &);
public:
    ExtraAnimSounds();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    ExtraAnimSounds & operator=(const ExtraAnimSounds &);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
public:
    BSTHashMap<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> SoundsMap;  // 0x18
};

class ExtraRefWeaponSounds : public BSExtraData {
    ExtraRefWeaponSounds(const ExtraRefWeaponSounds & arMapping);
public:
    ExtraRefWeaponSounds(const BGSSoundKeywordMapping & arMapping);
    virtual ~ExtraRefWeaponSounds();
private:
    ExtraRefWeaponSounds & operator=(const ExtraRefWeaponSounds &);
public:
    const BGSSoundKeywordMapping * pMapping;  // 0x18
    BSSoundHandle AttackHandle;  // 0x20
    BSSoundHandle ReverbHandle;  // 0x28
};

class ExtraActorValueStorage : public BSExtraData {
    ExtraActorValueStorage(const ExtraActorValueStorage &);
public:
    ExtraActorValueStorage();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert();
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    ExtraActorValueStorage & operator=(const ExtraActorValueStorage &);
public:
    ActorValueStorage kStorage;  // 0x18
};

class ExtraObjectBreakable : public BSExtraData {
    ExtraObjectBreakable(const ExtraObjectBreakable &);
public:
    ExtraObjectBreakable();
    static void InitializeBreakableData(TESObjectREFR & arRefr);
    static bool ContainsBreakableData(NiAVObject & ar3d);
    static NiAVObject * GetDestructionNode(NiAVObject & ar3d);
    bool DamageBodyHealth(float afDamageAmount, const TESObjectREFR & arRefr, NiAVObject & arBody3d);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR & arRefr);
    void Revert(TESObjectREFR & arRefr);
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    bool AttachBodiesBasedOnHealth(NiAVObject & ar3d) const;
    bool Initialize(NiAVObject & ar3d);
    void BreakOffBody(bhkNPCollisionObject & arColObj) const;
    ExtraObjectBreakable & operator=(const ExtraObjectBreakable &);
    BSTArray<float, BSTArrayHeapAllocator> BodyHealthA;  // 0x18
};

class ExtraObjectSavedDynamicIdles : public BSExtraData {
    ExtraObjectSavedDynamicIdles(const ExtraObjectSavedDynamicIdles &);
public:
    ExtraObjectSavedDynamicIdles();
    void StoreSavedIdles(const BSFixedString & arProjectName, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arSavedIdleA);
    const BSFixedString & QProjectName() const;
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> & QSavedIdleA() const;
private:
    ExtraObjectSavedDynamicIdles & operator=(const ExtraObjectSavedDynamicIdles &);
    BSTArray<BSFixedString, BSTArrayHeapAllocator> SavedIdleA;  // 0x18
    BSFixedString ProjectName;  // 0x30
};

class ExtraObjectSavedUnrecoverableSubgraphs : public BSExtraData {
    ExtraObjectSavedUnrecoverableSubgraphs(const ExtraObjectSavedUnrecoverableSubgraphs &);
public:
    ExtraObjectSavedUnrecoverableSubgraphs();
    void StoreSavedUnrecoverableSubgraphs(const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> & arSavedActiveButReleasedSubgraphAC, const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> & arLoadedButToBeReplacedBehaviorRootAC);
    void StoreSavedActiveButReleasedSubgraphHandles(const BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32> & arSavedActiveButReleasedSubgraphHandleAC);
    const BSTSmallArray<SubGraphData, 1> & QSavedActiveButReleasedSubgraphs() const;
    const BSTSmallArray<SubgraphHandle, 1> & QSavedActiveButReleasedSubgraphHandles() const;
    const BSTSmallArray<SubGraphData, 1> & QSavedLoadedButToBeReplacedSubgraphs() const;
private:
    ExtraObjectSavedUnrecoverableSubgraphs & operator=(const ExtraObjectSavedUnrecoverableSubgraphs &);
    BSTSmallArray<SubGraphData, 1> SavedActiveButReleasedSubgraphA;  // 0x18
    BSTSmallArray<SubgraphHandle, 1> SavedActiveButReleasedSubgraphHandleA;  // 0x98
    BSTSmallArray<SubGraphData, 1> SavedLoadedButToBeReplacedSubgraphA;  // 0xb0
};

class ExtraIgnoredAttractKeywords : public BSExtraData {
    ExtraIgnoredAttractKeywords(const ExtraIgnoredAttractKeywords &);
public:
    ExtraIgnoredAttractKeywords();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    ExtraIgnoredAttractKeywords & operator=(const ExtraIgnoredAttractKeywords &);
public:
    BSTArray<const BGSKeyword *, BSTArrayHeapAllocator> IgnoredKeywordsA;  // 0x18
};

class ExtraInteriorLODWorldspace : public BSExtraData {
    ExtraInteriorLODWorldspace(const ExtraInteriorLODWorldspace &);
public:
    ExtraInteriorLODWorldspace();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
private:
    ExtraInteriorLODWorldspace & operator=(const ExtraInteriorLODWorldspace &);
public:
    TESWorldSpace * pWorldSpace;  // 0x18
    NiPoint3 kOffset;  // 0x20
};

class ExtraBoneScaleMap : public BSExtraData {
    ExtraBoneScaleMap(const ExtraBoneScaleMap &);
public:
    ExtraBoneScaleMap();
    virtual ~ExtraBoneScaleMap();
private:
    ExtraBoneScaleMap & operator=(const ExtraBoneScaleMap &);
public:
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> * pMap;  // 0x18
};

class ExtraFXPickNodes : public BSExtraData {
    ExtraFXPickNodes(const ExtraFXPickNodes &);
public:
    ExtraFXPickNodes();
private:
    ExtraFXPickNodes & operator=(const ExtraFXPickNodes &);
public:
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> kFXPickNodesA;  // 0x18
    BSTArray<bool, BSTArrayHeapAllocator> bHitWaterA;  // 0x30
    BSTArray<float, BSTArrayHeapAllocator> fHitFractionA;  // 0x48
    BSTArray<float, BSTArrayHeapAllocator> fPickDistance;  // 0x60
};

class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    ExtraAnimGraphPreload(TESRace * apRace);
    virtual ~ExtraAnimGraphPreload();
    virtual unsigned int GetGraphVariableCacheSize() const;
    bool LoadAnimGraphs(Actor & arActor, TESObjectREFR * apFurniture);
    bool IsFinishedLoading();
    void ReloadWeaponGraph(Actor & arActor);
private:
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimGraph);
    virtual void BackgroundTaskFinishedLoading();
    void ReleaseInitialSubgraphs();
    void ReleaseFurnitureSubgraph();
public:
    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA;  // 0x30
    BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> DefaultIdleManagerRootsA;  // 0x48
    BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> WeaponIdleManagerRootsA;  // 0x80
    BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> FurnitureIdleManagerRootsA;  // 0xb8
    BSTSmallArray<SubgraphIdentifier, 2> DefaultSubGraphID;  // 0xf0
    BSTSmallArray<SubgraphIdentifier, 2> WeaponSubGraphID;  // 0x110
    BSTSmallArray<SubgraphIdentifier, 2> FurnitureSubGraphID;  // 0x130
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurniture;  // 0x150
    bool bInitialGraphsSet;  // 0x154
    bool bFurnitureGraphSet;  // 0x155
    bool bUse;  // 0x156
private:
    TESRace * pRace;  // 0x158
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x160
    bool bTaskCompleted;  // 0x164
};

class ExtraEssentialProtected : public BSExtraData {
public:
    enum Status : char {
        OVERRIDE_NONE,
        OVERRIDE_TRUE,
        OVERRIDE_FALSE,
    };
    ExtraEssentialProtected();
    void SetEssential(ExtraEssentialProtected::Status aStatus);
    ExtraEssentialProtected::Status QEssential() const;
    void SetProtected(ExtraEssentialProtected::Status aStatus);
    ExtraEssentialProtected::Status QProtected() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    ExtraEssentialProtected::Status Essential;  // 0x18
    ExtraEssentialProtected::Status Protected;  // 0x19
};

class ExtraInvestedGold : public BSExtraData {
public:
    ExtraInvestedGold();
    void AddInvestment(unsigned int aInvestment);
    unsigned int QAmount() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    unsigned int Amount;  // 0x18
};

class ExtraFurnitureEntryData : public BSExtraData {
    ExtraFurnitureEntryData(const ExtraFurnitureEntryData &);
public:
    ExtraFurnitureEntryData(IO_TASK_PRIORITY aePriority, const IKeywordFormBase & arRefrC, QueuedFile * apParent);
private:
    ExtraFurnitureEntryData & operator=(const ExtraFurnitureEntryData &);
    BSTSmartPointer<BShkbHkxDB::QueuedHandles, BSTSmartPointerGamebryoRefCount> spFurnitureTextData;  // 0x18
};

class ExtraVoiceType : public BSExtraData {
public:
    ExtraVoiceType();
    void SetVoiceType(BGSVoiceType * apVoiceType);
    BGSVoiceType * QVoiceType() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    BGSVoiceType * pVoiceType;  // 0x18
};
