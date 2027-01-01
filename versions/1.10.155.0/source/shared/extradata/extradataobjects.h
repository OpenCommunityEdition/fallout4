#pragma once
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsautolock.h"
#include "shared/ai/actorcause.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "bscore/bsttuple.h"
#include "shared/misc/lipsynchanimdb.h"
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
    ExtraAnimGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr);
    virtual ~ExtraAnimGraphManager();
    bool QAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arReturnedAnimGraphMgr) const;
    void SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr);
    float QAnimatedRefTimer() const { return fAnimatedRefMapTimer; }
    void SetAnimatedRefTimer(const float afTimerC) { fAnimatedRefMapTimer = afTimerC; }
    bool QForceUpdateOnce() const { return bForceUpdateOnce; }
    void SetForceUpdateOnce(const bool abForceUpdateOnceC) { bForceUpdateOnce = abForceUpdateOnceC; }
private:
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimGraphMgr;
    float fAnimatedRefMapTimer;
    bool bForceUpdateOnce;
};

class DismemberedLimb {
public:
    DismemberedLimb()
        : fOffset(0.0f), cLimb(0), bLimbExploded(false), bObjectArrayIdentical(false), bLimbRemoved(false), bDisintegrationEffect(false) {}
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
    bool bObjectArrayIdentical;
    bool bLimbRemoved;
    bool bDisintegrationEffect;
};

class ExtraDismemberedLimbs : public BSExtraData {
public:
    ExtraDismemberedLimbs();
    virtual ~ExtraDismemberedLimbs();
    bool Dismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb) const { return (sLimbs & (1 << aeLimb)) != 0; }
    bool QAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb) const { return (AppliedTo3D & (1 << aeLimb)) != 0; }
    void SetAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb) { AppliedTo3D |= 1 << aeLimb; }
    void ClearAppliedTo3D() { AppliedTo3D = 0; }
    void Dismember(TESObjectREFR *apRef, BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abExplodedLimb, const BSFixedString &arSeverRoot, float afOffset);
    void RemoveLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved);
    unsigned int GetDismemberedLimbCount() const { return DismemberedLimbs.QSize(); }
    DismemberedLimb *GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aiIndex) const;
    DismemberedLimb *GetDismemberedLimb(unsigned int aiIndex) const { return DismemberedLimbs[aiIndex]; }
    void SetCauseofDeath(BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath) { eCauseofDeath = aeDeath; }
    BGSBodyPartDefs::CAUSE_OF_DEATH GetCauseofDeath() const { return eCauseofDeath; }
    void SetDeathObject(TESForm *apObject) { pDeathObject = apObject; }
    TESForm *GetDeathObject() const { return pDeathObject; }
    void SetLastHitLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) { eLastHitLimb = aeLimb; }
    BGSBodyPartDefs::LIMB_ENUM GetLastHitLimb() const { return eLastHitLimb; }
    void SetEaten(bool abflag) { bEaten = abflag; }
    bool GetEaten() const { return bEaten; }
    bool GetExplodedTorso();
    bool CheckDismemberedLimbsIdentical(ExtraDismemberedLimbs *apDismemberedLimbs);
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb *, BSTArrayHeapAllocator> DismemberedLimbs;
    TESForm *pDeathObject;
    BGSBodyPartDefs::CAUSE_OF_DEATH eCauseofDeath;
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;
};

class ExtraCulledBone : public BSExtraData {
public:
    typedef BSTTuple<BSFixedString, BSFixedString> CulledBoneInfo;
    ExtraCulledBone(const BSFixedString &arCulledBone, const BSFixedString &arParentBone);
    ExtraCulledBone() : BSExtraData(EXTRA_CULLED_BONE) {}
    virtual ~ExtraCulledBone();
    void AddCulledBone(const BSFixedString &arCulledBoneC, const BSFixedString &arParentBoneC);
    void RemoveCulledBone(const BSFixedString &arCulledBoneC);
    void RemoveCulledBonesForParent(const BSFixedString &arParentBoneC);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> CulledBoneA;
};

class ExtraBiped : public BSExtraData {
public:
    ExtraBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped);
    virtual ~ExtraBiped();
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
};

struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};

class ExtraLight : public BSExtraData {
public:
    ExtraLight(const REFR_LIGHT &arLightData);
    virtual ~ExtraLight();
    REFR_LIGHT LightData;
};

class ExtraFollower : public BSExtraData {
public:
    struct FollowerInfo {
        bool operator==(const ExtraFollower::FollowerInfo &) const;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
        float fIntendedFollowDistance;
    };
    struct Compare {
        bool operator()(const ExtraFollower::FollowerInfo &arThis, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &arThat) const {
            return arThis.hActor == arThat;
        }
    };
    ExtraFollower() : BSExtraData(EXTRA_FOLLOWER) {}
    void RemoveNonFollowers(Actor &arLeader);
    BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray;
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
    REFR_LOCK() : cBaseLevel(0), pKey(0), cFlags(0), uiNumTries(0) {}
    LOCK_LEVEL GetLockLevel(TESObjectREFR *apOwner) const;
    void SetLockLevel(LOCK_LEVEL);
    int GetLevel(TESObjectREFR *apOwner) const;
    bool IsLocked() const { return cFlags & 1; }
    void SetLocked(bool abLocked);
    bool IsBroken() const;
    static bool IsInaccessible(LOCK_LEVEL aeLevel);
    bool QLeveled() const { return (cFlags & 4) >> 2; }
    void SetLeveled(bool abLeveled);
    static LOCK_LEVEL NumericValueToEnum(int aiVal);
    static unsigned char EnumToNumericValue(LOCK_LEVEL aeVal);
    unsigned char cBaseLevel;
    TESKey *pKey;
    char cFlags;
    unsigned int uiNumTries;
};

class ExtraLock : public BSExtraData {
public:
    ExtraLock(REFR_LOCK *apLock);
    ExtraLock() : BSExtraData(EXTRA_LOCK), pLock(new REFR_LOCK) {}
    virtual ~ExtraLock();
    void LockDoor() { pLock->SetLocked(true); }
    void UnLockDoor() { pLock->SetLocked(false); }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    REFR_LOCK *pLock;
};

class ExtraLeveledCreature : public BSExtraData {
public:
    ExtraLeveledCreature();
    TESActorBase *pOriginalBase;
    TESActorBase *pTemplateA[13];
};

class ExtraFromAlias : public BSExtraData {
public:
    ExtraFromAlias() : BSExtraData(EXTRA_FROMALIAS), pQuest(0), uiAliasID(0xFFFFFFFF) {}
    TESQuest *pQuest;
    unsigned int uiAliasID;
};

class ExtraOpenCloseActivateRef : public BSExtraData {
public:
    ExtraOpenCloseActivateRef() : BSExtraData(EXTRA_OPENCLOSEACTIVATE_REF) {}
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
};

class ExtraTeleport : public BSExtraData {
public:
    ExtraTeleport(DoorTeleportData *apTeleport);
    ExtraTeleport() : BSExtraData(EXTRA_TELEPORT), pTeleportData(0) {}
    virtual ~ExtraTeleport();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    DoorTeleportData *pTeleportData;
};

class ExtraTeleportName : public BSExtraData {
public:
    ExtraTeleportName() : BSExtraData(EXTRA_TELEPORT_NAME), pMessage(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSMessage *pMessage;
};

class ExtraMapMarker : public BSExtraData {
public:
    ExtraMapMarker(MapMarkerData *apMapData);
    ExtraMapMarker();
    virtual ~ExtraMapMarker();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    MapMarkerData *pMapData;
};

class ExtraAction : public BSExtraData {
public:
    ExtraAction(unsigned char aFlag, TESObjectREFR *apActionRef);
    ExtraAction(TESObjectREFR *aFlag);
    ExtraAction(unsigned char aFlag);
    ExtraAction();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned char eAction;
    TESObjectREFR *pActionRef;
};

class ExtraStartingPosition : public BSExtraData {
public:
    ExtraStartingPosition(TESObjectREFR *apRef);
    ExtraStartingPosition(BGSLocation *apRef) {
        startPosition.rot = NiPoint3::ZERO;
        startPosition.pos = startPosition.rot;
        pLocation = apRef;
    }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    FILE_POS_ROT startPosition;
    BGSLocation *pLocation;
};

class ExtraOriginalReference : public BSExtraData {
public:
    ExtraOriginalReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : BSExtraData(32), hReference(ahRef) {}
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QReference() const { return hReference; }
protected:
    void SetReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) { hReference = ahRef; }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
};

struct OWNERSHIP_DATA {
    OWNERSHIP_DATA() : pOwner(0), uiRefOwnerID(0), bNoCrime(false) {}
    void Copy(OWNERSHIP_DATA &arCopy) {
        pOwner = arCopy.pOwner;
        uiRefOwnerID = arCopy.uiRefOwnerID;
        bNoCrime = arCopy.bNoCrime;
    }
    TESForm *pOwner;
    unsigned int uiRefOwnerID;
    bool bNoCrime;
};

class ExtraOwnership : public BSExtraData {
public:
    ExtraOwnership() : BSExtraData(EXTRA_OWNERSHIP) {
        Data.pOwner = 0;
        Data.uiRefOwnerID = 0;
        Data.bNoCrime = false;
    }
    void Load(TESFile *apFile);
    void SetOwner(TESForm *apOwner);
    void SetOwnerFormID(unsigned int aiOwner);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    OWNERSHIP_DATA Data;
};

class ExtraLockList : public BSExtraData {
public:
    ExtraLockList(TESForm *apList);
    ExtraLockList();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESForm *pList;
};

class ExtraGlobal : public BSExtraData {
public:
    ExtraGlobal(TESGlobal *apGlobal);
    ExtraGlobal() : BSExtraData(EXTRA_GLOBAL), pGlobal(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESGlobal *pGlobal;
};

class ExtraRank : public BSExtraData {
public:
    ExtraRank(int aiRank);
    ExtraRank() : BSExtraData(EXTRA_RANK), iRank(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    int iRank;
};

class ExtraCount : public BSExtraData {
public:
    ExtraCount(short aiCount);
    ExtraCount() : BSExtraData(EXTRA_COUNT), iCount(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    short iCount;
};

class ExtraGhost : public BSExtraData {
public:
    ExtraGhost(bool abGhost);
    ExtraGhost();
    bool bGhost;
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
        SettingT<GameSettingCollection> *pHealthGS;
        SettingT<GameSettingCollection> *pPrefixWeapGS;
        SettingT<GameSettingCollection> *pPrefixArmoGS;
    };
    ExtraHealth(float afHealth);
    ExtraHealth() : BSExtraData(EXTRA_HEALTH), fHealth(0.0f) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    static const unsigned int HEALTH_PREFIX_COUNT = 6;
    static ExtraHealth::HealthPrefixGameSettings HealthPrefixData[6];
    float fHealth;
};

class ExtraTimeLeft : public BSExtraData {
public:
    ExtraTimeLeft(float afTime);
    ExtraTimeLeft() : BSExtraData(EXTRA_TIMELEFT), fTime(0.0f) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    float fTime;
};

class ExtraCharge : public BSExtraData {
public:
    ExtraCharge(float afCharge);
    ExtraCharge() : BSExtraData(EXTRA_CHARGE), fCharge(0.0f) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    float fCharge;
};

class ExtraSoul : public BSExtraData {
public:
    ExtraSoul(SOUL_LEVEL aeSoul);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    char cSoul;
};

class ExtraScale : public BSExtraData {
public:
    ExtraScale(float afScale) : BSExtraData(47), fScale(afScale) {}
    ExtraScale() : BSExtraData(EXTRA_SCALE), fScale(0.0f) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    float fScale;
};

class ExtraCachedScale : public BSExtraData {
public:
    ExtraCachedScale(float af3DScale, float afRefScale) : BSExtraData(176), f3DScale(af3DScale), fRefScale(afRefScale) {}
    ExtraCachedScale() : BSExtraData(EXTRA_CACHED_SCALE), f3DScale(0.0f), fRefScale(0.0f) {}
    float f3DScale;
    float fRefScale;
};

class ExtraFavorite : public BSExtraData {
public:
    ExtraFavorite(char acQuickkeyIndex) : BSExtraData(73), cQuickkeyIndex(acQuickkeyIndex) {}
    ExtraFavorite() : BSExtraData(EXTRA_FAVORITE), cQuickkeyIndex(-1) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    static const char FAV_NONE = -2;
    static const char FAV_DEFAULT = -1;
    char cQuickkeyIndex;
};

class ExtraSeed : public BSExtraData {
public:
    ExtraSeed(unsigned char aiSeed);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned char iSeed;
};

struct WORLD_LOCATION {
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    TESForm *pLocationForm;
    NiPoint3 locPt;
    float fZRot;
};

class ExtraPackageStartLocation : public BSExtraData {
public:
    ExtraPackageStartLocation(TESWorldSpace *apWorld, TESObjectCELL *apIntCell, const NiPoint3 &aPt, float afzrotation);
    ExtraPackageStartLocation();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    WORLD_LOCATION worldLoc;
};

class ExtraReferenceHandles : public BSExtraData {
public:
    ExtraReferenceHandles() : BSExtraData(EXTRA_REFERENCE_HANDLE) {}
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QOriginalReference() const { return hOriginalRef; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QContainerReference() const { return hContainerRef; }
protected:
    void SetOrigReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) { hOriginalRef = ahRef; }
    void SetContReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) { hContainerRef = ahRef; }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOriginalRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;
};

class ExtraMasterFileCell : public BSExtraData {
public:
    ExtraMasterFileCell(TESObjectCELL *apCell);
    TESObjectCELL *pMasterFileCell;
};

class ExtraLocation : public BSExtraData {
public:
    ExtraLocation(BGSLocation *apLoc);
    ExtraLocation() : BSExtraData(EXTRA_LOCATION), pLocation(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSLocation *pLocation;
};

class ExtraMasterLocation : public BSExtraData {
public:
    ExtraMasterLocation(BGSLocation *apLoc);
    BGSLocation *pMasterLoc;
};

class ExtraPackage : public BSExtraData {
public:
    ExtraPackage(TESPackage *apPack, int aiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, bool abcomplete, bool abactivated, bool abdoneonce);
    ExtraPackage();
    TESPackage *pPack;
    int iindex;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    bool bActionComplete;
    bool bActivated;
    bool bDoneOnce;
};

class ExtraTresPassPackage : public BSExtraData {
public:
    ExtraTresPassPackage(TrespassPackage *apPack);
    ExtraTresPassPackage() : BSExtraData(EXTRA_TRESPASS_PACKAGE), pPack(0) {}
    virtual ~ExtraTresPassPackage();
    TrespassPackage *pPack;
};

class ExtraPlayerCrimeList : public BSExtraData {
public:
    ExtraPlayerCrimeList(Crime *apCrime);
    ExtraPlayerCrimeList();
    virtual ~ExtraPlayerCrimeList();
    BSSimpleList<Crime *> *pCrime;
};

class ExtraLeveledItem : public BSExtraData {
public:
    ExtraLeveledItem(unsigned int aiLevItemFormID);
    ExtraLeveledItem() : BSExtraData(EXTRA_LEVELITEM), iLevItemFormID(0) {}
    unsigned int iLevItemFormID;
};

class ExtraOutfitItem : public BSExtraData {
public:
    ExtraOutfitItem(unsigned int aiID);
    ExtraOutfitItem() : BSExtraData(EXTRA_OUTFIT_ITEM), iID(0) {}
    unsigned int iID;
};

class ExtraPersistentCell : public BSExtraData {
public:
    ExtraPersistentCell(TESObjectCELL *apCell);
    ExtraPersistentCell();
    virtual ~ExtraPersistentCell();
    TESObjectCELL *pPersistentCell;
};

class ExtraRagDollData : public BSExtraData {
public:
    ExtraRagDollData();
    virtual ~ExtraRagDollData();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    RagDollData *pRagDollData;
};

class ExtraEncounterZone : public BSExtraData {
public:
    ExtraEncounterZone();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSEncounterZone *pZone;
};

struct MarkerUsedData {
    MarkerUsedData(unsigned int auiMarkerIndex, Actor *apActor, float afSeconds);
    MarkerUsedData();
    static const float fNeverExpire;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorinMarker;
    unsigned int uiMarkerId;
    AITimeStamp Expiration;
};

class ExtraUsedMarkers : public BSExtraData {
public:
    ExtraUsedMarkers();
    bool HasUsedMarker() const;
    bool GetMarkerUsed(unsigned int auiMarkerIndex) const;
    void SetMarkerUsed(unsigned int auiMarkerIndex, Actor &arActor, bool abVal);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int auiMarkerIndex) const;
private:
    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;
};

class ExtraReservedMarkers : public BSExtraData {
public:
    ExtraReservedMarkers();
    bool GetMarkerReserved(unsigned int auiMarkerIndex) const;
    void SetMarkerReserved(unsigned int auiMarkerIndex, Actor *apActor, bool abVal);
    bool IsMarkerReserved(unsigned int auiMarkerIndex) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerReserver(unsigned int auiMarkerIndex) const;
private:
    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> ReservedMarkerArray;
};

struct RunOncePackage {
    TESPackage *pPackage;
    char cday;
};

class ExtraRunOncePacks : public BSExtraData {
public:
    ExtraRunOncePacks();
    virtual ~ExtraRunOncePacks();
    void AddRunOncePack(TESPackage *apPack, char acDay);
    BSSimpleList<RunOncePackage *> *pPackageList;
};

class ExtraDistantData : public BSExtraData {
public:
    ExtraDistantData(const NiPoint3 &aNormal);
    ExtraDistantData();
    void UpdateFromLand(TESObjectLAND *apLand, const NiPoint3 &aCoord);
    NiPoint3 LandNormal;
};

struct EnableStateParentFileData {
    unsigned int iParentID;
    unsigned char cFlags;
};

class ExtraEnableStateParent : public BSExtraData {
public:
    ExtraEnableStateParent();
    bool IsInverse() { return cFlags & 1; }
    void SetInverse(bool abVal) {
        if (abVal)
            cFlags |= 1;
        else
            cFlags &= ~0x1;
    }
    bool ShouldPopIn() { return (cFlags >> 1) & 1; }
    void SetPopIn(bool abVal) {
        if (abVal)
            cFlags |= 2;
        else
            cFlags &= ~0x2;
    }
    bool ShouldPopOut() { return (cFlags >> 2) & 1; }
    void SetPopOut(bool abVal) {
        if (abVal)
            cFlags |= 4;
        else
            cFlags &= ~0x4;
    }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned char cFlags;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hParent;
};

class ExtraEnableStateChildren : public BSExtraData {
public:
    ExtraEnableStateChildren();
    virtual ~ExtraEnableStateChildren();
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ChildList;
};

class ExtraAttachRef : public BSExtraData {
public:
    ExtraAttachRef() : BSExtraData(EXTRA_ATTACH_REF) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttachRef;
};

class ExtraAttachRefChildren : public BSExtraData {
public:
    ExtraAttachRefChildren() : BSExtraData(EXTRA_ATTACH_REF_CHILDREN) { InitTransform.m_fScale = -1.0f; }
    NiTransform InitTransform;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ChildList;
};

class ExtraRandomTeleportMarker : public BSExtraData {
public:
    ExtraRandomTeleportMarker();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESObjectREFR *pMarker;
};

class ExtraAshPileRef : public BSExtraData {
public:
    ExtraAshPileRef();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAshPileRef;
};

class ExtraLocationRefType : public BSExtraData {
public:
    ExtraLocationRefType();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> LocRefTypeA;
};

class ExtraLeveledItemBase : public BSExtraData {
public:
    ExtraLeveledItemBase();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESLevItem *pLevItem;
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        typedef BSUInt128 LargeInt;
        LinkedRef(BGSKeyword *apKeyword, TESObjectREFR *apREFR) : pKeyword(apKeyword), pREFR(apREFR) {}
        LinkedRef() : pKeyword(0), pREFR(0) {}
        bool operator>(const ExtraLinkedRef::LinkedRef &arRight) const;
        bool operator==(const ExtraLinkedRef::LinkedRef &arRight) const { return pKeyword == arRight.pKeyword && pREFR == arRight.pREFR; }
        bool IsTransient() const;
        BGSKeyword *pKeyword;
        TESObjectREFR *pREFR;
    };
    ExtraLinkedRef();
    bool IsEmpty() const { return LinkedRefsA.QEmpty(); }
    TESObjectREFR *GetLinkedRef(BGSKeyword *apKey, bool abWarn) const;
    bool HasLinkedRef(BGSKeyword *apKey) const;
    void SetLinkedRef(BGSKeyword *apKey, TESObjectREFR *apRef, bool aIsFormID);
    void InitItem(TESForm *);
    bool QTransientRefs() const { return bTransientRefs; }
    void SetTransientRefs(bool abVal) { bTransientRefs = abVal; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static bool IsTransientLinkedRefKeyword(const BGSKeyword *apKeyword);
protected:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    TESObjectREFR *GetReferenceFromData(const ExtraLinkedRef::LinkedRef &arData, bool abWarn) const;
public:
    // Calls arFunc(keyword, reference) for the links.
    template <class Functor>
    void ForEachPair(const Functor &arFunc, bool abWarn = true) {
        LinkedRefsA.ForEach([&arFunc, this, &abWarn](const LinkedRef &arData) -> BSContainer::ForEachResult {
            return arFunc(arData.pKeyword, GetReferenceFromData(arData, abWarn));
        });
    }

protected:
    BSTSmallArray<ExtraLinkedRef::LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    struct LinkedRefChild {
        LinkedRefChild(BGSKeyword *apKeyword, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR) :
            pKeyword(apKeyword),
            hREFR(ahREFR) {
        }
        LinkedRefChild();
        bool operator==(const ExtraLinkedRefChildren::LinkedRefChild &arRight) const {
            return pKeyword == arRight.pKeyword && hREFR == arRight.hREFR;
        }
        BGSKeyword *pKeyword;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hREFR;
    };
    ExtraLinkedRefChildren();
    virtual ~ExtraLinkedRefChildren();
    BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild, 1> LinkedChildrenA;
};

class ExtraPowerLinks : public BSExtraData {
public:
    struct Element {
        Element(const ExtraPowerLinks::Element &arElement) : FormID(arElement.FormID), LinkType(arElement.LinkType) {}
        Element(unsigned int aFormID, unsigned int aLinkType) : FormID(aFormID), LinkType(aLinkType) {}
        Element() : FormID(0), LinkType(0) {}
        unsigned int FormID;
        unsigned int LinkType;
    };
    ExtraPowerLinks() : BSExtraData(EXTRA_POWER_LINKS) {}
    void Load(TESFile *apFile);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator> PowerLinksA;
};

struct REF_ACTIVATE_DATA {
    REF_ACTIVATE_DATA();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
    float fActivateDelay;
};

class ExtraActivateRef : public BSExtraData {
public:
    enum ACTIVATE_FLAGS {
        PARENT_ONLY = 1,
    };
    ExtraActivateRef();
    virtual ~ExtraActivateRef();
    void Copy(BSExtraData *apCopy);
    const REF_ACTIVATE_DATA *GetData(TESObjectREFR *apRef) const;
    REF_ACTIVATE_DATA *GetData(TESObjectREFR *apRef);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned char cActivateFlags;
    BSSimpleList<REF_ACTIVATE_DATA *> ParentList;
};

class ExtraActivateRefChildren : public BSExtraData {
public:
    ExtraActivateRefChildren();
    virtual ~ExtraActivateRefChildren();
    BSSimpleList<REF_ACTIVATE_DATA *> ChildList;
    float fActivateChildrenTimer;
};

class ExtraReflectedRefs : public BSExtraData {
public:
    ExtraReflectedRefs() : BSExtraData(EXTRA_REFLECTED_REFS) {}
    void InitItem(TESForm *);
    void Copy(BSExtraData *apCopy);
    void ClearReferenceData();
    REF_REFLECTED_DATA *GetRefData(TESObjectREFR *);
    void RemoveReference(TESObjectREFR *apRef);
    void AddReference(TESObjectREFR *apRef);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RefList;
};

class ExtraReflectorRefs : public BSExtraData {
public:
    ExtraReflectorRefs() : BSExtraData(EXTRA_REFLECTOR_REFS) {}
    void InitItem(TESForm *apOwner);
    void Copy(BSExtraData *apCopy);
    void ClearReferenceData();
    REF_REFLECTOR_DATA *GetRefData(TESObjectREFR *);
    void RemoveReference(TESObjectREFR *apRef);
    void AddReference(TESObjectREFR *apRef);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RefList;
};

class ExtraWaterLightRefs : public BSExtraData {
public:
    ExtraWaterLightRefs() : BSExtraData(EXTRA_WATER_LIGHT_REFS) {}
    virtual ~ExtraWaterLightRefs();
    void InitItem(TESForm *);
    void Copy(BSExtraData *apCopy);
    void ClearReferenceData();
    void RemoveReference(TESObjectREFR *apRef);
    void AddReference(TESObjectREFR *apRef);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSSimpleList<TESObjectREFR *> RefList;
};

class ExtraLitWaterRefs : public BSExtraData {
public:
    ExtraLitWaterRefs() : BSExtraData(EXTRA_LIT_WATER_REFS) {}
    virtual ~ExtraLitWaterRefs();
    void InitItem(TESForm *apOwner);
    void Copy(BSExtraData *apCopy);
    void ClearReferenceData();
    void RemoveReference(TESObjectREFR *apRef);
    void AddReference(TESObjectREFR *apRef);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSSimpleList<TESObjectREFR *> RefList;
};

class ExtraLevCreaModifier : public BSExtraData {
public:
    ExtraLevCreaModifier();
    float GetMultiplier() const;
    static float GetMultiplier(LEV_CREA_MODIFIER aeModifier);
    LeveledListAllBelowForce GetAllBelowForce() const;
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    LEV_CREA_MODIFIER eModifier;
};

class ExtraPoison : public BSExtraData {
public:
    ExtraPoison(AlchemyItem *apPoison, unsigned int auiCount) : BSExtraData(62), uiCount(auiCount), pPoison(0) { SetPoison(apPoison); }
    ExtraPoison() : BSExtraData(EXTRA_POISON), uiCount(1), pPoison(0) {}
    virtual ~ExtraPoison();
    AlchemyItem *QPoison();
    void SetPoison(AlchemyItem *apItem);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned int uiCount;
protected:
    AlchemyItem *pPoison;
};

class ExtraEnchantment : public BSExtraData {
public:
    ExtraEnchantment(EnchantmentItem *apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip) :
        BSExtraData(155),
        usCharge(ausCharge),
        bRemoveOnUnequip(abRemoveOnUnequip),
        pEnchantment(apEnchantment) {
    }
    ExtraEnchantment() : BSExtraData(EXTRA_ENCHANTMENT), usCharge(0), bRemoveOnUnequip(false), pEnchantment(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned short usCharge;
    bool bRemoveOnUnequip;
    EnchantmentItem *pEnchantment;
};

class ExtraLastFinishedSequence : public BSExtraData {
public:
    ExtraLastFinishedSequence(const char *apSequenceName);
    virtual ~ExtraLastFinishedSequence();
    void ReplaceSequenceName(const char *apSequenceName);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSFixedString LastSequenceName;
};

class ExtraSpawnContainer : public BSExtraData {
public:
    ExtraSpawnContainer();
    virtual ~ExtraSpawnContainer();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer;
};

class ExtraAcousticParent : public BSExtraData {
public:
    ExtraAcousticParent();
    virtual ~ExtraAcousticParent();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ParentSpace;
};

class ExtraEmittanceSource : public BSExtraData {
public:
    ExtraEmittanceSource();
    virtual ~ExtraEmittanceSource();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESForm *pSource;
};

class ExtraMultiBoundData : public BSExtraData {
public:
    ExtraMultiBoundData();
    virtual ~ExtraMultiBoundData();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    MultiBoundMarkerData *pBound;
};

class ExtraMultiBoundRef : public BSExtraData {
public:
    ExtraMultiBoundRef();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESObjectREFR *pBoundRef;
};

class ExtraMultiBound : public BSExtraData {
    ExtraMultiBound(const ExtraMultiBound &);
public:
    ExtraMultiBound();
    virtual ~ExtraMultiBound();
private:
    ExtraMultiBound &operator=(const ExtraMultiBound &);
public:
    NiPointer<BSMultiBound> spBound;
};

class ExtraPortal : public BSExtraData {
public:
    ExtraPortal();
    NiPointer<BSPortal> spPortal;
};

class ExtraRoom : public BSExtraData {
    ExtraRoom(const ExtraRoom &);
public:
    ExtraRoom();
    virtual ~ExtraRoom();
private:
    ExtraRoom &operator=(const ExtraRoom &);
public:
    NiPointer<BSMultiBoundRoom> spRoom;
};

struct OCCLUSION_PLANE_DATA {
    void Copy(OCCLUSION_PLANE_DATA *);
    NiPoint2 rHalfExtents;
    NiPoint3 rCenter;
    NiPoint3 rAxis;
    float fAngle;
};

class ExtraOcclusionShape : public BSExtraData {
public:
    ExtraOcclusionShape();
    NiPointer<BSOcclusionShape> spShape;
};

class ExtraItemDropper : public BSExtraData {
public:
    ExtraItemDropper();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDropper;
};

class ExtraDroppedItemList : public BSExtraData {
public:
    ExtraDroppedItemList();
    virtual ~ExtraDroppedItemList();
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > DroppedItemList;
};

class ExtraSavedAnimation : public BSExtraData {
public:
    ExtraSavedAnimation();
    virtual ~ExtraSavedAnimation();
    void DeleteBuffer();
    BGSLoadGameSubBuffer AnimationBuffer;
};

class ExtraSavedHavokData : public BSExtraData {
public:
    ExtraSavedHavokData();
    virtual ~ExtraSavedHavokData();
    void DeleteBuffer();
    BGSLoadGameSubBuffer HavokBuffer;
};

class ExtraFriendHits : public BSExtraData {
public:
    ExtraFriendHits();
    void AddHit();
    int GetHitCount();
    void RemoveOldHits();
    BSTArray<AITimeStamp, BSTArrayHeapAllocator> Hits;
};

class ExtraHeadingTarget : public BSExtraData {
public:
    ExtraHeadingTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) : BSExtraData(69), hTarget(ahTarget) {}
    ExtraHeadingTarget() : BSExtraData(EXTRA_HEAD_TRACK_TARGET) {}
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTarget() const { return hTarget; }
protected:
    void SetTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) { hTarget = ahTarget; }
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

class ExtraRefractionProperty : public BSExtraData {
public:
    ExtraRefractionProperty(float afRefractionPower);
    float fRefractionPower;
};

class ExtraStartingWorldOrCell : public BSExtraData {
public:
    ExtraStartingWorldOrCell();
    TESForm *pStartingWorldOrCell;
};

class ExtraEditorRef3DData : public BSExtraData {
public:
    ExtraEditorRef3DData();
    virtual ~ExtraEditorRef3DData();
    NiPointer<NiAVObject> m_spData3D;
    NiPointer<BSLines> m_spDataBound;
};

class ExtraEditorRefMoveData : public BSExtraData {
public:
    ExtraEditorRefMoveData(TESObjectREFR *apRef);
    NiPoint3 realAngle;
    NiPoint3 realLocation;
    NiPoint3 oldLocation;
};

class ExtraHasNoRumors : public BSExtraData {
public:
    ExtraHasNoRumors(bool abVal);
    ExtraHasNoRumors() : BSExtraData(EXTRA_NO_RUMORS), bNoRumors(false) {}
    bool bNoRumors;
};

class ExtraSound : public BSExtraData {
public:
    ExtraSound(BSSoundHandle apSound);
    virtual ~ExtraSound();
    BSSoundHandle pHandle;
};

struct BGSAwakeSoundData {
    enum State {
        ASD_PLAYING,
        ASD_PAUSED,
        ASD_STOPPED,
        ASD_COUNT,
    };
    BGSAwakeSoundData() : uiSoundFormID(0), fVolume(1.0f), eState(ASD_PLAYING) {}
    bool ShouldSave() const { return 1.0f > fVolume || eState != ASD_PLAYING; }
    bool IsDefault() const { return !hSound.IsValid() && fVolume == 1.0f && eState == ASD_PLAYING; }
    BSSoundHandle hSound;
    unsigned int uiSoundFormID;
    float fVolume;
    BGSAwakeSoundData::State eState;
};

class ExtraCreatureAwakeSound : public BSExtraData {
    ExtraCreatureAwakeSound(const ExtraCreatureAwakeSound &arData);
public:
    ExtraCreatureAwakeSound(const BGSAwakeSoundData &arData) : BSExtraData(EXTRA_CREATURE_AWAKE_SOUND), Data(arData) {}
    ExtraCreatureAwakeSound() : BSExtraData(EXTRA_CREATURE_AWAKE_SOUND) {}
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    bool ShouldSaveGame() { return 1.0f > Data.fVolume || Data.eState != BGSAwakeSoundData::ASD_PLAYING; }
private:
    ExtraCreatureAwakeSound &operator=(const ExtraCreatureAwakeSound &);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSAwakeSoundData Data;
};

class ExtraCreatureMovementSound : public BSExtraData {
public:
    ExtraCreatureMovementSound(BSSoundHandle apSound);
    BSSoundHandle pHandle;
};

class ExtraActivateLoopSound : public BSExtraData {
public:
    ExtraActivateLoopSound(BSSoundHandle apSound);
    virtual ~ExtraActivateLoopSound();
    BSSoundHandle pHandle;
};

class ExtraCanTalkToPlayer : public BSExtraData {
public:
    ExtraCanTalkToPlayer(bool abTalk);
    ExtraCanTalkToPlayer();
    void SetTalkToPlayer(bool);
    bool QTalkToPlayer() const { return bTalk; }
protected:
    bool bTalk;
};

class ExtraObjectHealth : public BSExtraData {
public:
    ExtraObjectHealth(float afHealth) : BSExtraData(85), fHealth(afHealth) {}
    ExtraObjectHealth() : BSExtraData(EXTRA_OBJECT_HEALTH), fHealth(0.0f) {}
    float fHealth;
};

struct NAVMESH_PORTAL {
    NAVMESH_PORTAL(const NAVMESH_PORTAL &aPortal) : pNavMesh(aPortal.pNavMesh), iTriIndex(aPortal.iTriIndex) {}
    NAVMESH_PORTAL(NavMesh *apNavMesh, unsigned short aiTriIndex) : pNavMesh(apNavMesh), iTriIndex(aiTriIndex) {}
    NAVMESH_PORTAL() : pNavMesh(0), iTriIndex(0) {}
    union {
        unsigned int NavMeshID;
        NavMesh *pNavMesh;
    };
    unsigned short iTriIndex;
};

class ExtraNavMeshPortal : public BSExtraData {
public:
    ExtraNavMeshPortal(NAVMESH_PORTAL apPortal);
    ExtraNavMeshPortal(NavMesh *apNavMesh, unsigned short aiTriIndex);
    ExtraNavMeshPortal();
    NAVMESH_PORTAL Portal;
};

class ExtraModelSwap : public BSExtraData {
public:
    ExtraModelSwap(TESModel *apModelSwap, TESForm *apModelSwapForm) :
        BSExtraData(88),
        pModelSwap(apModelSwap),
        pModelSwapForm(apModelSwapForm) {
    }
    ExtraModelSwap() : BSExtraData(EXTRA_MODEL_SWAP), pModelSwap(0), pModelSwapForm(0) {}
    TESModel *pModelSwap;
    TESForm *pModelSwapForm;
};

class ExtraRadius : public BSExtraData {
public:
    ExtraRadius(float afRadius) : BSExtraData(89), fRadius(afRadius) {}
    ExtraRadius() : BSExtraData(EXTRA_RADIUS), fRadius(0.0f) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    float fRadius;
};

class ExtraFactionChanges : public BSExtraData {
public:
    ExtraFactionChanges(const ExtraFactionChanges &arOther);
    ExtraFactionChanges();
    virtual ~ExtraFactionChanges();
    void ExpelFromFaction(TESFaction *apFaction);
    void AddToFaction(TESFaction *apFaction, int aiRank);
    bool SetFactionRank(TESFaction *apFaction, int aiRank);
    bool GetIsInFaction(const TESFaction *apFaction) const;
    bool GetIsExpelled(const TESFaction *apFaction) const;
    bool GetFactionRank(const TESFaction *apFaction, int &ariRank) const;
    int GetFactionRank(const TESFaction *) const;
    void ExpelFromAllFactions(TESActorBase *apActorBase);
    TESFaction *QCrimeFaction() const { return pCrimeFaction; }
    void SetCrimeFaction(TESFaction *apFaction) { pCrimeFaction = apFaction; }
    void ClearCrimeFaction() { bRemoveCrimeFaction = true; }
    bool IsCrimeFactionCleared() const { return bRemoveCrimeFaction; }
    void AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &arOther);
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &QFactionChanges() { return FactionChangesA; }
    const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &QFactionChanges() const { return FactionChangesA; }
    bool bRemoveCrimeFaction;
private:
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction *pCrimeFaction;
};

class ExtraActorCause : public BSExtraData {
public:
    ExtraActorCause() : BSExtraData(EXTRA_ACTOR_CAUSE) {}
    virtual ~ExtraActorCause() { spActorCause = 0; }
    void SetActorCause(ActorCause *apCause) { spActorCause = apCause; }
    ActorCause *GetActorCause() { return spActorCause; }
    NiPointer<ActorCause> spActorCause;
};

class ExtraAmmo : public BSExtraData {
public:
    ExtraAmmo(unsigned int auiCount) : BSExtraData(106), uiCount(auiCount) {}
    ExtraAmmo() : BSExtraData(EXTRA_AMMO), uiCount(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned int uiCount;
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
    RADIO_DATA() : fRadioStation(0.0f), fMinWeakSignalRange(0.0f), fMaxWeakSignalRange(0.0f), bIgnoreDistanceCheck(false) {}
    void Copy(RADIO_DATA *apCopy);
    float fRadioStation;
    float fMinWeakSignalRange;
    float fMaxWeakSignalRange;
    bool bIgnoreDistanceCheck;
};

class ExtraRadioData : public BSExtraData {
public:
    ExtraRadioData() : BSExtraData(EXTRA_RADIO_DATA) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    RADIO_DATA Data;
};

class ExtraCombatStyle : public BSExtraData {
public:
    ExtraCombatStyle(TESCombatStyle *apCombatStyle) : BSExtraData(101), pCombatStyle(apCombatStyle) {}
    ExtraCombatStyle() : BSExtraData(EXTRA_COMBAT_STYLE), pCombatStyle(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESCombatStyle *pCombatStyle;
};

class ExtraPrimitive : public BSExtraData {
public:
    ExtraPrimitive(BGSPrimitive *apPrimitive) : BSExtraData(103), pPrimitive(apPrimitive) {}
    ExtraPrimitive() : BSExtraData(EXTRA_PRIMITIVE), pPrimitive(0) {}
    virtual ~ExtraPrimitive();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSPrimitive *pPrimitive;
};

class ExtraPatrolRefData : public BSExtraData {
public:
    ExtraPatrolRefData(PatrolRefData *);
    ExtraPatrolRefData() : BSExtraData(EXTRA_PATROL_REF_DATA) {}
    virtual ~ExtraPatrolRefData();
    void Clear();
    void SetPatrolRefData(PatrolRefData *apPatrolRefData) { pPatrolData = apPatrolRefData; }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    PatrolRefData *pPatrolData;
};

class ExtraPatrolRefInUseData : public BSExtraData {
    ExtraPatrolRefInUseData();
public:
    ExtraPatrolRefInUseData(TESObjectREFR *apUser);
    virtual ~ExtraPatrolRefInUseData() {}
    bool GetCanBeUsedBy(const TESObjectREFR *apPotentialUser);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned int User;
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
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedRefs[4];
};

class ExtraOcclusionPlaneRefData : public BSExtraData {
public:
    ExtraOcclusionPlaneRefData(OcclusionPlaneLinkedRefData *);
    ExtraOcclusionPlaneRefData() : BSExtraData(EXTRA_OCCLUSION_PLANE_REF_DATA) {}
    virtual ~ExtraOcclusionPlaneRefData() { Clear(); }
    void Clear() {
        delete pData;
        pData = 0;
    }
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData *apData) { pData = apData; }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    OcclusionPlaneLinkedRefData *pData;
};

class PortalLinkedRefData {
public:
    PortalLinkedRefData();
    static const unsigned int LinkedRefCountC = 2;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedRefs[2];
};

class ExtraPortalRefData : public BSExtraData {
public:
    ExtraPortalRefData(PortalLinkedRefData *);
    ExtraPortalRefData() : BSExtraData(EXTRA_PORTAL_REF_DATA), pData(0) {}
    virtual ~ExtraPortalRefData() { Clear(); }
    void Clear() {
        delete pData;
        pData = 0;
    }
    void SetPortalLinkedRefData(PortalLinkedRefData *apData) { pData = apData; }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    PortalLinkedRefData *pData;
};

class RoomRefData {
public:
    RoomRefData() : cMaster(0), pLightingTemplate(0), pImageSpace(0) {}
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > PortalList;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > RoomList;
    unsigned char cMaster;
    BGSLightingTemplate *pLightingTemplate;
    TESImageSpace *pImageSpace;
};

class ExtraRoomRefData : public BSExtraData {
public:
    ExtraRoomRefData(RoomRefData *apData);
    ExtraRoomRefData();
    virtual ~ExtraRoomRefData() { Clear(); }
    void Clear() {
        delete pData;
        pData = 0;
    }
    void SetRoomLinkedRefData(RoomRefData *apData) { pData = apData; }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    RoomRefData *pData;
};

class ExtraPackageData : public BSExtraData {
public:
    ExtraPackageData(ActorPackageData *apData) : BSExtraData(108), pActorPackageData(apData) {}
    ExtraPackageData() : BSExtraData(EXTRA_PACKAGE_DATA), pActorPackageData(0) {}
    virtual ~ExtraPackageData();
    ActorPackageData *pActorPackageData;
};

class CollisionData {
public:
    CollisionData(COL_LAYER);
    CollisionData() : eLayer(L_ACTORZONE) {}
    COL_LAYER QLayer() { return eLayer; }
    void SetLayer(COL_LAYER aeLayer) { eLayer = aeLayer; }
protected:
    COL_LAYER eLayer;
};

class ExtraCollisionData : public BSExtraData {
public:
    ExtraCollisionData(CollisionData *apData) : BSExtraData(110), pCollisionData(apData) {}
    ExtraCollisionData();
    virtual ~ExtraCollisionData() { delete pCollisionData; }
    void SetCollisionData(CollisionData *apCollisionData) { pCollisionData = apCollisionData; }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    CollisionData *pCollisionData;
};

class ExtraGuardedRefData : public BSExtraData {
public:
    struct GuardInfo {
        bool operator==(const ExtraGuardedRefData::GuardInfo &arThat) const {
            return GuardFormID == arThat.GuardFormID && iGuardActiveTimeStamp == arThat.iGuardActiveTimeStamp &&
                   bOldStyleGuardPackage == arThat.bOldStyleGuardPackage;
        }
        void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
        void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
        unsigned int GuardFormID;
        __int64 iGuardActiveTimeStamp;
        bool bOldStyleGuardPackage;
    };
    ExtraGuardedRefData();
    virtual ~ExtraGuardedRefData();
    void AddGuard(Actor *apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);
    void RemoveGuard(Actor *apActor);
    bool IsEmpty() const;
    void NotifyGuardsAboutActivation(TESObjectREFR *apObject, TESObjectREFR *apActionRef);
protected:
    static bool FindGuardByFormIDFunc(const ExtraGuardedRefData::GuardInfo &arGuardArrayEntry, const unsigned int &arGuardFormID);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
protected:
    BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator> Guards;
};

class SayOnceTopicInfos {
public:
    SayOnceTopicInfos(TESTopicInfo *, int, float);
    SayOnceTopicInfos() : pInfo(0), iDateStamp(-1), fHourStamp(-1.0f) {}
    TESTopicInfo *pInfo;
    int iDateStamp;
    float fHourStamp;
};

class ExtraSayTopicInfoOnceADay : public BSExtraData {
public:
    ExtraSayTopicInfoOnceADay(SayOnceTopicInfos *apInfo);
    ExtraSayTopicInfoOnceADay();
    virtual ~ExtraSayTopicInfoOnceADay();
    BSSimpleList<SayOnceTopicInfos *> *pListofSaidOnceTopicInfos;
};

class ExtraSayToTopicInfo : public BSExtraData {
public:
    ExtraSayToTopicInfo(DialogueItem *apItem, const BGSSoundOutput *apOutput, const BGSSoundCategory *apCategory);
    ExtraSayToTopicInfo();
    virtual ~ExtraSayToTopicInfo();
    void SetTopic(TESTopic *apTopic);
    void SetVoiceDone(bool abDone);
    void SetDialogueItem(DialogueItem *);
    void SetSoundID(unsigned int aiId) { SoundID = aiId; }
    void SetSoundHandle(const BSSoundHandle &);
    void SetLipHandle(const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > &);
    TESTopic *pTopic;
    DialogueItem *pItem;
    BGSDialogueBranch *pExclusiveBranch;
    BSSoundHandle SoundHandle;
    const BGSSoundOutput *pSoundOutput;
    const BGSSoundCategory *pCategory;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    bool bVoicePaused;
    bool bVoiceDone;
    unsigned int SoundID;
    NiControllerSequence *pTalkingSequence;
    BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipFile;
};

class ExtraIgnoredBySandbox : public BSExtraData {
public:
    ExtraIgnoredBySandbox();
};

struct ExtraFollowerSwimBreadcrumb {
    ExtraFollowerSwimBreadcrumb();
    ~ExtraFollowerSwimBreadcrumb();
    NiPoint3 StartLocation;
    unsigned int StartNavMeshID;
    NiPoint3 EndLocation;
    unsigned int EndNavMeshID;
    bool bEnteringWater;
};

class ExtraFollowerSwimBreadcrumbs : public BSExtraData {
public:
    ExtraFollowerSwimBreadcrumbs();
    virtual ~ExtraFollowerSwimBreadcrumbs();
    bool UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID);
    const ExtraFollowerSwimBreadcrumb *GetFirstCrumb();
    void RemoveFirstCrumb();
private:
    void AddCrumb(ExtraFollowerSwimBreadcrumb &);
    BREADCRUMB_STATE eLeaderState;
    NiPoint3 LeaderLocation;
    unsigned int LeaderNavMeshID;
    BSSimpleList<ExtraFollowerSwimBreadcrumb *> CrumbList;
};

struct BGSRefAliasInstanceData {
    BGSRefAliasInstanceData(TESQuest *apQuest, const BGSRefAlias *apAlias, const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apInstancePackagesA);
    BGSRefAliasInstanceData();
    ~BGSRefAliasInstanceData();
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    TESQuest *pQuest;
    const BGSRefAlias *pAlias;
    const BSTArray<TESPackage *, BSTArrayHeapAllocator> *pInstancedPackagesA;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    ExtraAliasInstanceArray();
    virtual ~ExtraAliasInstanceArray();
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> &QAliasArray() { return pAliasArrayA; }
    void AddAlias(TESQuest *apQuest, const BGSRefAlias *apAlias, const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apPackArrayA);
    void RemoveAlias(const BGSRefAlias *apAlias);
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor &arkFunctor);
    bool IsEmpty() const { return pAliasArrayA.QSize() == 0; }
    TESPackage *FindCurrentPackage(Actor *apActor);
    TESPackage *FindSpectatorOverrideInteruptPackage(Actor *apActor);
    TESPackage *FindCorpseOverrideInteruptPackage(Actor *apActor);
    TESPackage *FindGuardWarnOverrideInteruptPackage(Actor *apActor);
    TESPackage *FindEnterCombatOverrideInteruptPackage(Actor *apActor);
    void PrinttoDebugtxtPackageList(IDebugText *apDebugText);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR *apRef);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    bool HasKeyWord(const BGSKeyword *apKeyword) const;
    bool HasQuestObject() const;
    bool HasNonStartsEnabledAlias() const;
    bool IsEssential() const;
    bool IsProtected() const;
    unsigned int GetAliasID(TESQuest *apQuest) const;
private:
    static int PrioritySortFunc(const BGSRefAliasInstanceData &arAlias1, const BGSRefAliasInstanceData &arAlias2);
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
};

class ExtraPromotedRef : public BSExtraData {
public:
    ExtraPromotedRef();
    bool IsOwner(TESForm *apOwner) const;
    void AddOwner(TESForm *apOwner);
    void RemoveOwner(TESForm *apOwner);
    unsigned int QOwnerCount() { return PromotedRefOwners.QSize(); }
    template <class Functor>
    void ForEachOwner(const Functor &arFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
        PromotedRefOwners.ForEach(arFunc);
    }
protected:
    static BSSpinLock Lock;
    BSTArray<TESForm *, BSTArrayHeapAllocator> PromotedRefOwners;
};

class ExtraLargeRefOwnerCells : public BSExtraData {
public:
    ExtraLargeRefOwnerCells() : BSExtraData(EXTRA_LARGEREF_OWNERCELLS) {}
    void AddOwner(TESForm *apOwner) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
        AddUnique(OwnerCellsA, apOwner);
    }
    void RemoveOwner(TESForm *apOwner) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
        RemoveFirstEqualFast(OwnerCellsA, apOwner);
    }
    bool IsEmpty() const { return OwnerCellsA.QEmpty(); }

    template <class Functor>
    void ForEachOwner(Functor &arFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autolock(Lock);
        OwnerCellsA.ForEach(arFunc);
    }
protected:
    static BSSpinLock Lock;
    BSTArray<TESForm *, BSTArrayHeapAllocator> OwnerCellsA;
};

class ExtraAnimationSequencer : public BSExtraData {
public:
    ExtraAnimationSequencer();
    virtual ~ExtraAnimationSequencer();
    BGSAnimationSequencer *QSequencer() { return pSequencer; }
protected:
    BGSAnimationSequencer *pSequencer;
};

struct ExtraLightDataStruct {
    ExtraLightDataStruct(float, float, float, float, float, float);
    ExtraLightDataStruct() :
        fFOV(fDefaultFOV),
        fFade(fDefaultFade),
        fEndDistanceCap(fDefaultEndDistanceCap),
        fShadowDepthBias(fDefaultShadowDepthBias),
        fSpotNearClip(fDefaultSpotNearClip),
        fVolumetricLightIntensity(fDefaultVolumetricLightIntensity) {
    }
    bool IsDefault() const {
        return fFOV == fDefaultFOV && fFade == fDefaultFade && fEndDistanceCap == fDefaultEndDistanceCap &&
               fShadowDepthBias == fDefaultShadowDepthBias && fSpotNearClip == fDefaultSpotNearClip &&
               fVolumetricLightIntensity == fDefaultVolumetricLightIntensity;
    }
    static float fDefaultFOV;
    static float fDefaultFade;
    static float fDefaultEndDistanceCap;
    static float fDefaultShadowDepthBias;
    static float fDefaultSpotNearClip;
    static float fDefaultVolumetricLightIntensity;
    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fSpotNearClip;
    float fVolumetricLightIntensity;
};

class ExtraLightData : public BSExtraData {
public:
    ExtraLightData(float, float, float, float, float, float);
    ExtraLightData() : BSExtraData(EXTRA_LIGHT_DATA) {
        Data.fFOV = ExtraLightDataStruct::fDefaultFOV;
        Data.fFade = ExtraLightDataStruct::fDefaultFade;
        Data.fEndDistanceCap = ExtraLightDataStruct::fDefaultEndDistanceCap;
        Data.fShadowDepthBias = ExtraLightDataStruct::fDefaultShadowDepthBias;
        Data.fSpotNearClip = ExtraLightDataStruct::fDefaultSpotNearClip;
        Data.fVolumetricLightIntensity = ExtraLightDataStruct::fDefaultVolumetricLightIntensity;
    }
    bool IsDefault() const {
        return ExtraLightDataStruct::fDefaultFOV == Data.fFOV && ExtraLightDataStruct::fDefaultFade == Data.fFade && ExtraLightDataStruct::fDefaultEndDistanceCap == Data.fEndDistanceCap && ExtraLightDataStruct::fDefaultShadowDepthBias == Data.fShadowDepthBias && ExtraLightDataStruct::fDefaultSpotNearClip == Data.fSpotNearClip && ExtraLightDataStruct::fDefaultVolumetricLightIntensity == Data.fVolumetricLightIntensity;
    }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    ExtraLightDataStruct Data;
};

class ExtraSceneData : public BSExtraData {
public:
    ExtraSceneData(BGSScene *apScene) : BSExtraData(146), pScene(apScene) {}
    ExtraSceneData() : BSExtraData(EXTRA_SCENE), pScene(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSScene *pScene;
};

class ExtraBadPosition : public BSExtraData {
public:
    ExtraBadPosition() : BSExtraData(EXTRA_BAD_POSITION) {}
};

class ExtraHeadTrackingWeight : public BSExtraData {
public:
    ExtraHeadTrackingWeight() : BSExtraData(EXTRA_HEADTRACKING_WEIGHT), fWeight(0.0f) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    float fWeight;
};

class ExtraFavorCost : public BSExtraData {
public:
    ExtraFavorCost() : BSExtraData(EXTRA_FAVOR_COST), fCost(0.0f) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    float fCost;
};

class ExtraMissingRefIDs : public BSExtraData {
public:
    struct ActivateParentID {
        ActivateParentID(unsigned int auiID, float afDelay) : uiRefID(auiID), fActivateDelay(afDelay) {}
        ActivateParentID();
        bool operator>(const ExtraMissingRefIDs::ActivateParentID &) const;
        bool operator==(const ExtraMissingRefIDs::ActivateParentID &) const;
        unsigned int uiRefID;
        float fActivateDelay;
    };
    ExtraMissingRefIDs() : BSExtraData(EXTRA_MISSING_REF_IDS), uiEnableParentID(0), uiAttachRefID(0) {}
    void AddActivateParentData(unsigned int auiID, float afDelay) { ActivateParentA.Add(auiID, afDelay); }
    bool GetActivateParentData(unsigned int auiSearchID, float &arfOutDelay) const {
        bool bfound = false;
        unsigned int uisize = ActivateParentA.QSize();
        for (unsigned int i = 0; i < uisize; ++i) {
            if (ActivateParentA[i].uiRefID == auiSearchID) {
                arfOutDelay = ActivateParentA[i].fActivateDelay;
                bfound = true;
                break;
            }
        }
        return bfound;
    }
    void SetEnableParentID(unsigned int auiID) { uiEnableParentID = auiID; }
    TESObjectREFR *GetEnableParentRef() const {
        TESForm *pform = TESForm::GetFormByNumericID(uiEnableParentID);
        return pform ? pform->IsReference() : 0;
    }
    void SetAttachRefID(unsigned int auiID) { uiAttachRefID = auiID; }
    TESObjectREFR *GetAttachRef() const {
        TESForm *pform = TESForm::GetFormByNumericID(uiAttachRefID);
        return pform ? pform->IsReference() : 0;
    }
    BSTSmallArray<ExtraMissingRefIDs::ActivateParentID, 1> ActivateParentA;
    unsigned int uiEnableParentID;
    unsigned int uiAttachRefID;
};

class ExtraModRank : public BSExtraData {
public:
    ExtraModRank() : BSExtraData(EXTRA_MODRANK), uiRank(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned int uiRank;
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
    ExtraTextDisplayData()
        : BSExtraData(EXTRA_TEXTDISPLAY_DATA), pDisplayNameText(0), pOwnerQuest(0), uiOwnerInstance(TYPE_UNINITIALIZED), pTextPairA(0),
          usCustomNameLength(0) {}
    ExtraTextDisplayData(BGSMessage *apMessage, TESQuest *apQuest, unsigned int auiInstance)
        : BSExtraData(EXTRA_TEXTDISPLAY_DATA), pDisplayNameText(apMessage), pOwnerQuest(apQuest), uiOwnerInstance(auiInstance),
          pTextPairA(0), usCustomNameLength(0) {}
    static void ParseDisplayName(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString, const BGSMessage &arDisplayName, const TESBoundObject *apBaseObject, const TESQuest *apOwnerQuest, unsigned int auiOwnerInstance);
    const BSFixedStringCS &GetDisplayName(TESBoundObject *apBaseObject);
    void ClearCachedName();
    void SetCustomName(ExtraTextDisplayData &apName);
    void SetCustomName(const char *apName);
    bool QCustomName() const { return !pDisplayNameText && !pOwnerQuest && uiOwnerInstance == 0xFFFFFFFE; }
    bool QCanHaveCustomName() const { return !pDisplayNameText && !pOwnerQuest; }
    void ReplaceTagsInString(BSStringT<char, -1, DynamicMemoryManagementPol> &arInOutString) const;
    void SetTextPair(const BSFixedString &arString, TESForm *apForm);
    const TESForm *GetTextPairValue(const BSFixedString &arString) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
protected:
    void BuildDisplayName(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString, TESBoundObject *apBaseObject) const;
    void StripCustomNameSuffix();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSFixedStringCS DisplayName;
    BGSMessage *pDisplayNameText;
    TESQuest *pOwnerQuest;
    unsigned int uiOwnerInstance;
protected:
    BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator> *pTextPairA;
    unsigned short usCustomNameLength;
};

class ExtraAttachedArrows3D : public BSExtraData {
public:
    class DataItem {
    public:
        DataItem() {
            spArrow3D = 0;
            uiTimeStamp = 0;
            pSource = 0;
        }
        void Clear() {
            spArrow3D = 0;
            uiTimeStamp = 0;
            pSource = 0;
        }
        bool operator==(const ExtraAttachedArrows3D::DataItem &arCompare) const {
            return spArrow3D == arCompare.spArrow3D && uiTimeStamp == arCompare.uiTimeStamp;
        }
        bool ReplaceWith(NiAVObject *apNew3D, BGSProjectile *apSource);
        bool ReplaceWithNULL() { return ReplaceWith(0, 0); }
        bool IsExpired() const;
        bool IsVisible() const;
        bool IsFadingOut() const;
        unsigned __int64 GetClockTicksElapsed() const;
        void FadeOut();
        void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
        void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
        void FinishLoadGame(NiAVObject *ap3DRoot);
        bool GetTreeIndex(NiAVObject *ap3DRoot, unsigned short &arusIndex) const;
    private:
        NiPointer<NiAVObject> spArrow3D;
        unsigned __int64 uiTimeStamp;
        BGSProjectile *pSource;
    };
private:
    ExtraAttachedArrows3D() : BSExtraData(EXTRA_ATTACHED_ARROWS_3D), usNextStorage(0), usOldestStorage(0) {}
public:
    ExtraAttachedArrows3D(unsigned int auiMaxSize) : BSExtraData(EXTRA_ATTACHED_ARROWS_3D), usNextStorage(0), usOldestStorage(0) {
        DataArray.SetSize(auiMaxSize);
    }
    virtual ~ExtraAttachedArrows3D();
    void Add(NiAVObject *ap3D, BGSProjectile *apSource);
    void Update(bool abFade);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(NiAVObject *ap3DRoot);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator> DataArray;
    unsigned short usNextStorage;
    unsigned short usOldestStorage;
};

class ExtraAlphaCutoff : public BSExtraData {
public:
    ExtraAlphaCutoff() : BSExtraData(EXTRA_ALPHA_CUTOFF), ucCutoff(0), ucOriginalCutoff(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned char ucCutoff;
    unsigned char ucOriginalCutoff;
};

class ExtraHorse : public BSExtraData {
public:
    ExtraHorse(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHorse) : BSExtraData(123), hHorseRef(aHorse) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHorseRef;
};

class ExtraForcedTarget : public BSExtraData {
public:
    ExtraForcedTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) : BSExtraData(157), hTarget(ahTarget) {}
    ExtraForcedTarget() : BSExtraData(EXTRA_FORCED_TARGET) {}
    virtual ~ExtraForcedTarget() {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

class ExtraForcedLandingMarker : public BSExtraData {
public:
    ExtraForcedLandingMarker(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahLandingMarker) :
        BSExtraData(164),
        hLandingMarker(ahLandingMarker) {
    }
    ExtraForcedLandingMarker() : BSExtraData(EXTRA_FORCED_LANDING_MARKER) {}
    virtual ~ExtraForcedLandingMarker() {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingMarker;
};

class ExtraUniqueID : public BSExtraData {
public:
    ExtraUniqueID() : BSExtraData(EXTRA_UNIQUE_ID), usUniqueID(0), uiBaseID(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    unsigned short usUniqueID;
    unsigned int uiBaseID;
};

class ExtraFlags : public BSExtraData {
public:
    ExtraFlags() : BSExtraData(EXTRA_FLAGS), uiFlags(0) {}
    void SetFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    bool QFlag(EXTRA_FLAGS_ENUM aeFlag) const { return (uiFlags & aeFlag) != 0; }
    bool QAnyFlagsSet() const { return uiFlags != 0; }
    void Copy(const ExtraFlags &arCopy) { uiFlags = arCopy.uiFlags; }
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
private:
    unsigned int uiFlags;
};

class ExtraRefrPath : public BSExtraData {
public:
    enum PATH_TYPE {
        TRANSLATION,
        SPLINE,
    };
    ExtraRefrPath();
    void SetupTranslation(const NiPoint3 &arStartPos, const NiPoint3 &arStartEuler, const NiPoint3 &arGoalPos, const NiPoint3 &arGoalEuler, float afSpeed, float afMaxRotSpeed);
    void SetupSpline(const NiPoint3 &arStartPos, const NiPoint3 &arStartEuler, const NiPoint3 &arGoalPos, const NiPoint3 &arGoalEuler, float afTangentMagnitude, float afSpeed, float afMaxRotSpeed);
    bool ComputeNextPosition(const NiPoint3 &arCurEuler, float afTime, NiPoint3 &arOutPosition, NiPoint3 &arOutEuler, bool &arbOutSendAlmostDoneEvent);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    const NiPoint3 &QStartPos() const;
    const NiPoint3 &QGoalPos() const;
    const NiPoint3 &QStartEuler() const;
    const NiPoint3 &QGoalEuler() const;
private:
    NiPoint3 StartPos;
    NiPoint3 StartTangent;
    NiPoint3 StartEuler;
    NiPoint3 GoalPos;
    NiPoint3 GoalTangent;
    NiPoint3 GoalEuler;
    float fSpeed;
    float fMaxRotSpeed;
    float fCurrentParameter;
    ExtraRefrPath::PATH_TYPE eType;
};

class ExtraDecalGroup : public BSExtraData {
public:
    ExtraDecalGroup();
    virtual ~ExtraDecalGroup();
    BGSDecalGroup *pDecalGroup;
};

class ExtraCellWaterEnvMap : public BSExtraData {
public:
    ExtraCellWaterEnvMap() : BSExtraData(EXTRA_CELL_WATER_ENV_MAP) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESTexture WaterEnvMap;
};

struct CellGrassData {
    ~CellGrassData();
    unsigned __int64 uiGrassTypeKey;
    BSFixedString GrassModelKey;
    NiPointer<BSInstanceTriShape> pTriShape;
    BSTArray<unsigned int, BSTArrayHeapAllocator> HandleA;
};

class ExtraCellGrassData : public BSExtraData {
public:
    ExtraCellGrassData();
    BSTArray<CellGrassData *, BSTArrayHeapAllocator> GrassHandleA;
    NiPointer<AddCellGrassTask> spAddGrassTask;
};

class ExtraInteraction : public BSExtraData {
    ExtraInteraction(const ExtraInteraction &arspInteraction);
public:
    ExtraInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &arspInteraction);
    bool ShouldSave(TESObjectREFR *apRef);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    static void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(Actor *apActor);
    template <class Functor>
    void ForEach(const Functor &arFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autolock(Lock);
        InteractionsA.ForEach(arFunc);
    }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    ExtraInteraction &operator=(const ExtraInteraction &);
public:
    static BSSpinLock Lock;
    BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> InteractionsA;
};

class ExtraWaterData : public BSExtraData {
public:
    ExtraWaterData(BGSWaterCollisionManager::BGSWaterUpdateI *apWater);
    virtual ~ExtraWaterData();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> spWater;
    BSCurrent::ActionArray *pCurrentArray;
};

class ExtraWaterCurrentZoneData : public BSExtraData {
public:
    ExtraWaterCurrentZoneData() : BSExtraData(EXTRA_WATER_CURRENT_ZONE_DATA) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSCurrent::Action *, BSTDefaultScatterTable> ReferenceToActionMap;
    BSCurrent::Action *pCellAction;
    TESObjectCELL *pAffectedCell;
    NiPoint3 kAngularVelocity;
    NiPoint3 kLinearVelocity;
};

class ExtraGroupConstraint : public BSExtraData {
public:
    ExtraGroupConstraint(int aiConstraintType, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahEntityB, const BSFixedString &arAttachNodeNameA, const BSFixedString &arAttachNodeNameB, const NiPoint3 &arConstraintOffsetA, const NiPoint3 &arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB);
    ExtraGroupConstraint();
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void FinishLoadGame(TESObjectREFR *apRef);
    void Revert(TESObjectREFR *apRef);
    void ConfigureConstraint(TESObjectREFR *, bool);
    int iConstraintType;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hEntityB;
    BSFixedString AttachNodeNameA;
    BSFixedString AttachNodeNameB;
    NiPoint3 ConstraintOffsetA;
    NiPoint3 ConstraintOffsetB;
    unsigned int uiOriginalCollisionGroupB;
    float fDynamicMassScaleB;
};

class ExtraScriptedAnimDependence : public BSExtraData {
public:
    ExtraScriptedAnimDependence();
    virtual ~ExtraScriptedAnimDependence();
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void Revert(TESObjectREFR &arRef);
    void FinishLoadGame(TESObjectREFR &arRef);
    void AddScriptedDependentManager(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arHandle);
    bool RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arHandle);
private:
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int>, BSTArrayHeapAllocator> DependentManagerA;
};

class ExtraRaceData : public BSExtraData {
public:
    ExtraRaceData();
    virtual ~ExtraRaceData();
    NiPointer<QueuedFile> spPreloadedRaceData;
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
        static const unsigned char VersionSC = 13;
        float fSlack;
        float fThickness;
        NiPoint3 HalfExtents;
    };
    struct ParamData_Untilv24 : public ExtraBendableSplineParams::ParamData_Untilv13 {
        ParamData_Untilv24();
        float fFlexibility;
        float fWindSensibility;
        bool bEndDetached;
    };
    struct ParamData : public ExtraBendableSplineParams::ParamData_Untilv13 {
        ParamData();
        static const unsigned char VersionSC = 25;
        static const unsigned char FormVersionSC = 131;
        bool bEndDetached;
    };
    ExtraBendableSplineParams();
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    bool IsDefault() const;
    ExtraBendableSplineParams::ParamData Data;
};

class ExtraKeywords : public BSExtraData {
public:
    typedef BSTTuple<const BGSKeyword *, bool> KeywordOverride;
    ExtraKeywords() : BSExtraData(EXTRA_KEYWORDS) {}
    void AddOverride(const BGSKeyword &arKeyword, bool aKeywordAdded);
    void RemoveOverride(const BGSKeyword &arKeyword);
    bool GetOverride(const BGSKeyword &arKeyword, bool &arKeywordAdded) const;
    void ApplyOverrides(BSScrapArray<const BGSKeyword *> &arOutKeywords) const;
    bool ApplyOverrides(const BGSKeyword &arKeyword, bool aAlreadyFound) const;
    void Copy(const ExtraKeywords &arToCopy);
    unsigned int QEmpty() const { return Overrides.QSize() == 0; }
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    BSTArray<BSTTuple<const BGSKeyword *, bool>, BSTArrayHeapAllocator> Overrides;
    BSReadWriteLock KeywordLock;
};

class ExtraInstanceData : public BSExtraData {
public:
    ExtraInstanceData(const TESBoundObject *apBase, TBO_InstanceData *apData);
    ExtraInstanceData();
    void Copy(const ExtraInstanceData *apCopy);
    const TESBoundObject *pBase;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spData;
};

class ExtraMaterialSwap : public BSExtraData {
public:
    ExtraMaterialSwap() : BSExtraData(EXTRA_MATERIAL_SWAP), pSwap(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSMaterialSwap *pSwap;
};

class ExtraPowerArmor : public BSExtraData {
    ExtraPowerArmor(const ExtraPowerArmor &);
public:
    ExtraPowerArmor();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(Actor &);
private:
    ExtraPowerArmor &operator=(const ExtraPowerArmor &);
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArmorFurniture;
    unsigned int uiArmorFurnitureCollisionGroup;
    TESRace *pArmorRace;
    char cState;
    bool bAllowExit;
};

class ExtraPowerArmorPreload : public BSExtraData {
public:
    ExtraPowerArmorPreload();
    virtual ~ExtraPowerArmorPreload();
    NiPointer<QueuedFile> spPreloadedPowerArmorData;
    bool bPostProcessed;
};

class ExtraInputEnableLayer : public BSExtraData {
    ExtraInputEnableLayer(const ExtraInputEnableLayer &);
public:
    ExtraInputEnableLayer();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    ExtraInputEnableLayer &operator=(const ExtraInputEnableLayer &);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pLayer;
};

class ExtraDirectAtTarget : public BSExtraData {
    ExtraDirectAtTarget(const ExtraDirectAtTarget &);
public:
    ExtraDirectAtTarget();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    ExtraDirectAtTarget &operator=(const ExtraDirectAtTarget &);
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

class ExtraProjectedDecalData : public BSExtraData {
public:
    struct ProjectedDecalData {
        ProjectedDecalData() {
            fHeightScale = 1.0f;
            fWidthScale = 1.0f;
        }
        bool GetIsDefault() const { return 1.0f == fWidthScale && 1.0f == fHeightScale; }
        float fWidthScale;
        float fHeightScale;
    };
private:
    ExtraProjectedDecalData(const ExtraProjectedDecalData &);
public:
    ExtraProjectedDecalData() : BSExtraData(EXTRA_PROJECTED_DECAL_DATA) {
        Data.fHeightScale = 0.0f;
        Data.fWidthScale = 0.0f;
    }
    bool GetIsDefault() const;
private:
    ExtraProjectedDecalData &operator=(const ExtraProjectedDecalData &);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    ExtraProjectedDecalData::ProjectedDecalData Data;
};

class ExtraRangedDistOverride : public BSExtraData {
    ExtraRangedDistOverride(const ExtraRangedDistOverride &);
public:
    ExtraRangedDistOverride() : BSExtraData(EXTRA_RANGEDISTOVERRIDE) {}
    bool GetIsDefault() const;
private:
    ExtraRangedDistOverride &operator=(const ExtraRangedDistOverride &);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    float fMinDistance;
    float fMaxDistance;
};

class ExtraSoundOutputOverride : public BSExtraData {
    ExtraSoundOutputOverride(const ExtraSoundOutputOverride &);
public:
    ExtraSoundOutputOverride() : BSExtraData(EXTRA_SOUND_OUTPUT), pOutputModel(0) {}
    bool GetIsDefault() const;
private:
    ExtraSoundOutputOverride &operator=(const ExtraSoundOutputOverride &);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSSoundOutput *pOutputModel;
};

class ExtraActivateText : public BSExtraData {
public:
    ExtraActivateText() : BSExtraData(EXTRA_ACTIVATE_TEXT), pActivateText(0) {}
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BGSMessage *pActivateText;
};

class ExtraRadioReceiver : public BSExtraData {
    ExtraRadioReceiver(const ExtraRadioReceiver &arData);
public:
    ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData &arData) : BSExtraData(192), Data(arData) {}
    ExtraRadioReceiver() : BSExtraData(EXTRA_RADIO_RECEIVER) {
        Data.pOutputOverride = 0;
        Data.fFrequency = 0.0f;
        Data.fVolume = 0.0f;
        Data.bActive = true;
        Data.NoStatic = false;
    }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    ExtraRadioReceiver &operator=(const ExtraRadioReceiver &);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    TESObjectACTIDefs::RadioReceiverData Data;
};

class ExtraRadioRepeater : public BSExtraData {
public:
    ExtraRadioRepeater(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float, float, bool);
    ExtraRadioRepeater()
        : BSExtraData(EXTRA_RADIO_REPEATER), TransmitterToRepeat(BSUntypedPointerHandle<21, 5>::hNull), InnerRadius(0.0f), OuterRadius(0.0f), UnlimitedRange(false) {}
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR &arRef);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TransmitterToRepeat;
    float InnerRadius;
    float OuterRadius;
    bool UnlimitedRange;
};

class ExtraAnimSounds : public BSExtraData {
public:
    class SoundData : public BSIntrusiveRefCounted {
        SoundData(const ExtraAnimSounds::SoundData &);
    public:
        SoundData(const BSFixedString &arNodeName, unsigned int aDescriptorID) : NodeName(arNodeName), DescriptorID(aDescriptorID) {}
        SoundData() : DescriptorID(0) {}
        bool operator==(const ExtraAnimSounds::SoundData &arOther) const {
            return NodeName == arOther.NodeName && DescriptorID == arOther.DescriptorID;
        }
        bool operator!=(const ExtraAnimSounds::SoundData &arOther) const { return !(*this == arOther); }
    private:
        ExtraAnimSounds::SoundData &operator=(const ExtraAnimSounds::SoundData &);
    public:
        BSFixedString NodeName;
        unsigned int DescriptorID;
    };
    typedef BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount> SoundDataSmartPtr;
private:
    ExtraAnimSounds(const ExtraAnimSounds &);
public:
    ExtraAnimSounds() : BSExtraData(EXTRA_ANIM_SOUNDS) {}
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    ExtraAnimSounds &operator=(const ExtraAnimSounds &);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    BSTHashMap<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> SoundsMap;
};

class ExtraRefWeaponSounds : public BSExtraData {
    ExtraRefWeaponSounds(const ExtraRefWeaponSounds &arMapping);
public:
    ExtraRefWeaponSounds(const BGSSoundKeywordMapping &arMapping);
    virtual ~ExtraRefWeaponSounds();
private:
    ExtraRefWeaponSounds &operator=(const ExtraRefWeaponSounds &);
public:
    const BGSSoundKeywordMapping *pMapping;
    BSSoundHandle AttackHandle;
    BSSoundHandle ReverbHandle;
};

class ExtraActorValueStorage : public BSExtraData {
    ExtraActorValueStorage(const ExtraActorValueStorage &);
public:
    ExtraActorValueStorage() : BSExtraData(EXTRA_ACTOR_VALUE_STORAGE) {}
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void Revert();
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    ExtraActorValueStorage &operator=(const ExtraActorValueStorage &);
public:
    ActorValueStorage kStorage;
};

class ExtraObjectBreakable : public BSExtraData {
    ExtraObjectBreakable(const ExtraObjectBreakable &);
public:
    ExtraObjectBreakable() : BSExtraData(EXTRA_OBJECT_BREAKABLE) {}
    static void InitializeBreakableData(TESObjectREFR &arRefr);
    static bool ContainsBreakableData(NiAVObject &ar3d);
    static NiAVObject *GetDestructionNode(NiAVObject &ar3d);
    bool DamageBodyHealth(float afDamageAmount, const TESObjectREFR &arRefr, NiAVObject &arBody3d);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoadGame(TESObjectREFR &arRefr);
    void Revert(TESObjectREFR &arRefr);
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
    bool AttachBodiesBasedOnHealth(NiAVObject &ar3d) const;
    bool Initialize(NiAVObject &ar3d);
    void BreakOffBody(bhkNPCollisionObject &arColObj) const;
    ExtraObjectBreakable &operator=(const ExtraObjectBreakable &);
    BSTArray<float, BSTArrayHeapAllocator> BodyHealthA;
};

class ExtraObjectSavedDynamicIdles : public BSExtraData {
    ExtraObjectSavedDynamicIdles(const ExtraObjectSavedDynamicIdles &);
public:
    ExtraObjectSavedDynamicIdles() : BSExtraData(EXTRA_SAVED_DYNAMIC_IDLES) {}
    void StoreSavedIdles(const BSFixedString &arProjectName, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSavedIdleA);
    const BSFixedString &QProjectName() const { return ProjectName; }
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> &QSavedIdleA() const { return SavedIdleA; }
private:
    ExtraObjectSavedDynamicIdles &operator=(const ExtraObjectSavedDynamicIdles &);
    BSTArray<BSFixedString, BSTArrayHeapAllocator> SavedIdleA;
    BSFixedString ProjectName;
};

class ExtraObjectSavedUnrecoverableSubgraphs : public BSExtraData {
    ExtraObjectSavedUnrecoverableSubgraphs(const ExtraObjectSavedUnrecoverableSubgraphs &);
public:
    ExtraObjectSavedUnrecoverableSubgraphs() : BSExtraData(EXTRA_SAVED_UNRECOVERABLE_SUBGRAPHS) {}
    void StoreSavedUnrecoverableSubgraphs(const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &arSavedActiveButReleasedSubgraphAC, const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &arLoadedButToBeReplacedBehaviorRootAC);
    void StoreSavedActiveButReleasedSubgraphHandles(const BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32> &arSavedActiveButReleasedSubgraphHandleAC);
    const BSTSmallArray<SubGraphData, 1> &QSavedActiveButReleasedSubgraphs() const { return SavedActiveButReleasedSubgraphA; }
    const BSTSmallArray<SubgraphHandle, 1> &QSavedActiveButReleasedSubgraphHandles() const { return SavedActiveButReleasedSubgraphHandleA; }
    const BSTSmallArray<SubGraphData, 1> &QSavedLoadedButToBeReplacedSubgraphs() const { return SavedLoadedButToBeReplacedSubgraphA; }
private:
    ExtraObjectSavedUnrecoverableSubgraphs &operator=(const ExtraObjectSavedUnrecoverableSubgraphs &);
    BSTSmallArray<SubGraphData, 1> SavedActiveButReleasedSubgraphA;
    BSTSmallArray<SubgraphHandle, 1> SavedActiveButReleasedSubgraphHandleA;
    BSTSmallArray<SubGraphData, 1> SavedLoadedButToBeReplacedSubgraphA;
};

class ExtraIgnoredAttractKeywords : public BSExtraData {
    ExtraIgnoredAttractKeywords(const ExtraIgnoredAttractKeywords &);
public:
    ExtraIgnoredAttractKeywords() : BSExtraData(EXTRA_IGNORED_ATTRACT_KEYWORDS) {}
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    ExtraIgnoredAttractKeywords &operator=(const ExtraIgnoredAttractKeywords &);
public:
    BSTArray<const BGSKeyword *, BSTArrayHeapAllocator> IgnoredKeywordsA;
};

class ExtraInteriorLODWorldspace : public BSExtraData {
    ExtraInteriorLODWorldspace(const ExtraInteriorLODWorldspace &);
public:
    ExtraInteriorLODWorldspace() : BSExtraData(EXTRA_INTERIOR_LOD_WORLDSPACE) {}
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
private:
    ExtraInteriorLODWorldspace &operator=(const ExtraInteriorLODWorldspace &);
public:
    TESWorldSpace *pWorldSpace;
    NiPoint3 kOffset;
};

class ExtraBoneScaleMap : public BSExtraData {
    ExtraBoneScaleMap(const ExtraBoneScaleMap &);
public:
    ExtraBoneScaleMap() : BSExtraData(EXTRA_ACTOR_BONE_SCALE_MAP), pMap(0) {}
    virtual ~ExtraBoneScaleMap();
private:
    ExtraBoneScaleMap &operator=(const ExtraBoneScaleMap &);
public:
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *pMap;
};

class ExtraFXPickNodes : public BSExtraData {
    ExtraFXPickNodes(const ExtraFXPickNodes &);
public:
    ExtraFXPickNodes() : BSExtraData(EXTRA_ACTOR_FX_PICK_NODES) {}
private:
    ExtraFXPickNodes &operator=(const ExtraFXPickNodes &);
public:
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> kFXPickNodesA;
    BSTArray<bool, BSTArrayHeapAllocator> bHitWaterA;
    BSTArray<float, BSTArrayHeapAllocator> fHitFractionA;
    BSTArray<float, BSTArrayHeapAllocator> fPickDistance;
};

class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    ExtraAnimGraphPreload(TESRace *apRace);
    virtual ~ExtraAnimGraphPreload();
    virtual unsigned int GetGraphVariableCacheSize() const;
    bool LoadAnimGraphs(Actor &arActor, TESObjectREFR *apFurniture);
    bool IsFinishedLoading();
    void ReloadWeaponGraph(Actor &arActor);
private:
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &aspAnimGraph);
    virtual void BackgroundTaskFinishedLoading();
    void ReleaseInitialSubgraphs();
    void ReleaseFurnitureSubgraph();
public:
    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA;
    BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> DefaultIdleManagerRootsA;
    BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> WeaponIdleManagerRootsA;
    BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> FurnitureIdleManagerRootsA;
    BSTSmallArray<SubgraphIdentifier, 2> DefaultSubGraphID;
    BSTSmallArray<SubgraphIdentifier, 2> WeaponSubGraphID;
    BSTSmallArray<SubgraphIdentifier, 2> FurnitureSubGraphID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
    bool bUse;
private:
    TESRace *pRace;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    bool bTaskCompleted;
};

class ExtraEssentialProtected : public BSExtraData {
public:
    enum Status : char {
        OVERRIDE_NONE,
        OVERRIDE_TRUE,
        OVERRIDE_FALSE,
    };
    ExtraEssentialProtected() : BSExtraData(EXTRA_ESSENTIAL_PROTECTED) {}
    void SetEssential(ExtraEssentialProtected::Status aStatus) { Essential = aStatus; }
    ExtraEssentialProtected::Status QEssential() const { return Essential; }
    void SetProtected(ExtraEssentialProtected::Status aStatus) { Protected = aStatus; }
    ExtraEssentialProtected::Status QProtected() const { return Protected; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    ExtraEssentialProtected::Status Essential;
    ExtraEssentialProtected::Status Protected;
};

class ExtraInvestedGold : public BSExtraData {
public:
    ExtraInvestedGold() : BSExtraData(EXTRA_REF_INVESTED_GOLD), Amount(0) {}
    void AddInvestment(unsigned int aInvestment) { Amount += aInvestment; }
    unsigned int QAmount() const { return Amount; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    unsigned int Amount;
};

class ExtraFurnitureEntryData : public BSExtraData {
    ExtraFurnitureEntryData(const ExtraFurnitureEntryData &);
public:
    ExtraFurnitureEntryData(IO_TASK_PRIORITY aePriority, const IKeywordFormBase &arRefrC, QueuedFile *apParent);
private:
    ExtraFurnitureEntryData &operator=(const ExtraFurnitureEntryData &);
    BSTSmartPointer<BShkbHkxDB::QueuedHandles, BSTSmartPointerGamebryoRefCount> spFurnitureTextData;
};

class ExtraVoiceType : public BSExtraData {
public:
    ExtraVoiceType() : BSExtraData(EXTRA_VOICE_TYPE), pVoiceType(0) {}
    void SetVoiceType(BGSVoiceType *apVoiceType) { pVoiceType = apVoiceType; }
    BGSVoiceType *QVoiceType() const { return pVoiceType; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    BGSVoiceType *pVoiceType;
};
