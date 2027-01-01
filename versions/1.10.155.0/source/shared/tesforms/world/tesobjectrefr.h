#pragma once
#include "shared/tesforms/objects/tesobjectstat.h"
#include "bsmain/xinisetting.h"
#include "shared/misc/bgsinventorylist.h"
#include "bscore/bsttuple.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/enums.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class Actor;
class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSComponent;
class BGSDamageType;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEncounterZone;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSInventoryList;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLocalizedString;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSObjectInstance;
class BGSObjectInstanceExtra;
class BGSOutfit;
class BGSRefAlias;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BGSScene;
class BGSSoundCategory;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSTextureSet;
class BGSVoiceType;
class BGSWorldLocation;
class BSAnimationGraphManager;
class BSExtraData;
class BSFaceGenNiNode;
class BSFadeNode;
class BSFixedString;
class BSLight;
class BSMultiBound;
class BSMultiBoundRoom;
class BSSoundHandle;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueItem;
class DialogueResponse;
class DoorTeleportData;
class Explosion;
class ExtraDataList;
class ExtraInteraction;
class ExtraLock;
class Hazard;
class INISettingCollection;
class MagicCaster;
class MagicItem;
class MagicTarget;
class MapMarkerData;
class MultiBoundMarkerData;
class NiAVObject;
class NiCollisionGroup;
class NiControllerManager;
class NiLight;
class NiMatrix3;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class Projectile;
class RagDollData;
class RefrInteraction;
class TBO_InstanceData;
class TESActorBase;
class TESAmmo;
class TESBoundObject;
class TESContainer;
class TESFaction;
class TESFile;
class TESGlobal;
class TESLevItem;
class TESModel;
class TESNPC;
class TESObjectARMO;
class TESObjectCELL;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESQuest;
class TESRace;
class TESTopic;
class TESTopicInfo;
class TESWaterForm;
class TESWorldSpace;
class TargetEntry;
class TeleportPath;
class TrapData;
class TrapEntry;
class bhkNPCollisionObject;
class bhkNPCollisionObjectBase;
class bhkWorld;
class hkVector4f;
struct BGSBehaviorRootData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct CALCED_OBJECT;
struct DISTANT_3D_REF_DATA;
struct FORM;
struct FORM_GROUP;
struct INSTANCE_FILTER;
struct LOADED_REF_DATA;
struct OBJ_REFR;
struct RADIO_DATA;
struct REFR_LIGHT;
struct REFR_LOCK;
struct hknpBodyId;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BGSObjectInstanceT;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;
template <class T> class NiPointer;
template <class T> class SettingT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T> struct ForEachReferenceFunc;
template <int T, int U> class BSUntypedPointerHandle;
template <int T> class BSStaticStringT;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace BSProceduralGeometry { namespace BendableSpline { struct GenerationParams; }}
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace MagicUtilities { struct QuickReleaseParameters; }
namespace TESModelDB { class TESQueuedHandles; }
namespace TESObjectACTIDefs { struct RadioReceiverData; }
namespace TESObjectREFRDef { class IAliasFunctor; }
namespace bhkWorldNS { struct ObjectRecData; }

namespace ActorValueEvents {

struct ActorValueChangedEvent {
private:
    ActorValueChangedEvent(const ActorValueEvents::ActorValueChangedEvent &);
public:
    ActorValueChangedEvent(const ActorValueInfo &arActorValue, TESObjectREFR *apOwnerOfValue)
        : rActorValue(arActorValue), pOwnerOfValue(apOwnerOfValue) {}
private:
    ActorValueEvents::ActorValueChangedEvent &operator=(const ActorValueEvents::ActorValueChangedEvent &);
public:
    const ActorValueInfo &rActorValue;
    TESObjectREFR *pOwnerOfValue;
};

}  // namespace ActorValueEvents

struct AttachMapManager {
    static void KillSDM();
};

namespace Activation {

struct Event {
    Event(const Actor *apActivator, const TESObjectREFR *apObjectActivated) : pActivator(apActivator), pActivated(apObjectActivated) {}
    const Actor *pActivator;
    const TESObjectREFR *pActivated;
};

}  // namespace Activation

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject *pObjectReference;
};

struct DISTANT_3D_REF_DATA {
    TESBoundObject *pBaseObj;
    NiPoint3 PosNorm;
    float fScaleColor;
    NiPoint3 Rotation;
};

enum LOADED_DATA_FLAGS {
    LOADED_DATA_HAVOK_INITED = 1,
    LOADED_DATA_HAS_ADDON_FLAGS,
    LOADED_DATA_PRIMITIVE = 4,
    LOADED_DATA_WATER_ADDED = 8,
    LOADED_DATA_HAS_MOVE_CHANGE_FLAG = 16,
    LOADED_DATA_IS_ANIMATED_REF = 32,
    LOADED_DATA_IS_OPENCLOSEONLY = 64,
    LOADED_DATA_WANTS_DYNAMIC = 128,
    LOADED_DATA_HAS_ATTACHED_MARKERS = 256,
    LOADED_DATA_ANIMATED_MAP_REF_REMOVED = 512,
    LOADED_DATA_ANIMATION_GRAPH_CAN_BE_DISABLED = 0x400,
    LOADED_DATA_NO_COLLISION = 0x800,
    LOADED_DATA_HAS_PICK_NODES = 0x1000,
    LOADED_DATA_REF_ATTACHED = 0x2000,
    LOADED_DATA_REF_SEARCH_FOR_LIGHTS = 0x4000,
    LOADED_DATA_REF_IN_WORKSHOP_ZONE = 0x8000,
};

struct LOADED_REF_DATA {
    LOADED_REF_DATA();
    void SetFlag(unsigned int aiFlag, bool abValue) {
        if (abValue)
            iFlags |= aiFlag;
        else
            iFlags &= ~aiFlag;
    }
    bool GetFlag(unsigned int aiFlag) { return (aiFlag & iFlags) != 0; }
    BSModelDB::HandleListHead HandleList;
    NiPointer<NiAVObject> m_spData3D;
    TESWaterForm *pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    unsigned short iFlags;
    short iUnderwaterCount;
};

class TESObjectSTAT;
extern TESObjectSTAT *pBoundMarker;
extern TESObjectSTAT *pRoomMarker;

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    struct RemoveItemData {
        typedef BSTSmallArray<unsigned int, 4> StackData;
        RemoveItemData(TESBoundObject *apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID, TESObjectREFR *apOtherCont, const NiPoint3 *apDropLoc, const NiPoint3 *apRotate)
            : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc), pRotate(apRotate) {
            if (auiStackID != 0xFFFFFFFF)
                StackDataA.Add(auiStackID);
        }
        BSTSmallArray<unsigned int, 4> StackDataA;
        TESBoundObject *pObject;
        int iNumber;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR *pOtherContainer;
        const NiPoint3 *pDropLoc;
        const NiPoint3 *pRotate;
    };
    class FindRefFunctor {
        FindRefFunctor(const TESObjectREFR::FindRefFunctor &arRef);
    public:
        FindRefFunctor(TESObjectREFR &arRef) : rRef(arRef), bFound(false), uiStackID(0) {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem &arExtra);
        BSContainer::ForEachResult operator()(const ExtraDataList &arExtra);
        bool QFound() const { return bFound; }
        unsigned int QFoundStackID() const { return uiStackID; }
    private:
        TESObjectREFR::FindRefFunctor &operator=(const TESObjectREFR::FindRefFunctor &);
        TESObjectREFR &rRef;
        bool bFound;
        unsigned int uiStackID;
    };
    class AddOutfitFunctor {
    public:
        AddOutfitFunctor(TESObjectREFR *apRef, unsigned short ausLevel, BGSOutfit *apOutfit)
            : pRef(apRef), pOutfit(apOutfit), usLevel(ausLevel) {}
        void SetOutfit(BGSOutfit *apOutfit) { pOutfit = apOutfit; }
        BSContainer::ForEachResult operator()(TESForm *apForm);
    private:
        TESObjectREFR *pRef;
        BGSOutfit *pOutfit;
        unsigned short usLevel;
    };
    class HandleOutfitItemsFunctor {
    public:
        union SecondData {
            union {
                ExtraDataList *pExtra;
                unsigned int uiStackID;
            };
        };
        typedef BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> OutfitObjectData;
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
        virtual BSContainer::ForEachResult operator()(const BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> &arItem) = 0;
    protected:
        HandleOutfitItemsFunctor(const TESObjectREFR::HandleOutfitItemsFunctor &);
    public:
        HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR &arInventoryOwner)
            : uiStackIndex(0), uiOutfitID(auiOutfitID), pCurrentObject(0), rInventoryOwner(arInventoryOwner), SetSecondDataFn(SetSecondDataAsStackIndex) {}
        BSContainer::ForEachResult operator()(const ExtraDataList &arItem);
        void HandleCollectedItems();
        static void SetSecondDataAsExtraData(ExtraDataList &, unsigned int, TESObjectREFR::HandleOutfitItemsFunctor::SecondData &);
        static void SetSecondDataAsStackIndex(ExtraDataList &, unsigned int auiStackID, TESObjectREFR::HandleOutfitItemsFunctor::SecondData &arSecondData) {
            arSecondData.uiStackID = auiStackID;
        }
    protected:
        TESObjectREFR::HandleOutfitItemsFunctor &operator=(const TESObjectREFR::HandleOutfitItemsFunctor &);
        BSTArray<BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator> OutfitObjectCollectionA;
        unsigned int uiStackIndex;
        unsigned int uiOutfitID;
        TESBoundObject *pCurrentObject;
        TESObjectREFR &rInventoryOwner;
        void (*SetSecondDataFn)(ExtraDataList &, unsigned int, TESObjectREFR::HandleOutfitItemsFunctor::SecondData &);
    };
    class IsObjectStackEquippedFunctor {
    public:
        IsObjectStackEquippedFunctor(TESBoundObject *apObject, unsigned int auiStackID)
            : pObject(apObject), uiStackID(auiStackID), bEquipped(false) {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem &arStack);
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &arStack);
        bool QEquipped() const { return bEquipped; }
    private:
        TESBoundObject *pObject;
        unsigned int uiStackID;
        bool bEquipped;
    };
    class FindLeveledItemObjectFunctor {
    public:
        FindLeveledItemObjectFunctor(unsigned int aiLevItemFormID)
            : iLevItemFormID(aiLevItemFormID), pFoundObj(0), pCurrentItem(0), uiStackID(0xFFFFFFFF), uiCount(0) {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem &arStack);
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &arStack);
        bool QFound() const { return pFoundObj != 0; }
        TESBoundObject *QFoundObj() const { return pFoundObj; }
        unsigned int QFoundStackID() const { return uiStackID; }
        unsigned int QCount() const { return uiCount; }
    private:
        unsigned int iLevItemFormID;
        TESBoundObject *pFoundObj;
        const BGSInventoryItem *pCurrentItem;
        unsigned int uiStackID;
        unsigned int uiCount;
    };
    struct TESAudioAcousticSpaceAutoLocker {
        TESAudioAcousticSpaceAutoLocker();
        ~TESAudioAcousticSpaceAutoLocker();
    };
    struct CullOrShowReferencesFunctor {
        CullOrShowReferencesFunctor(bool);
        BSContainer::ForEachResult operator()(TESObjectREFR *apRef);
        bool bShow;
    };
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3 &arOriginalLocation, NiPoint3 &arOriginalAngle, TESForm *&arpLocationForm, TESForm *apLocationForm);
    virtual BGSLocation *GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation *apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo *);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC) {}
    virtual void GetPreviousDynamicIdleCRCS(unsigned int *apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer *GetSequencer() const;
    virtual bool QCanUpdateSync() const { return true; }
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage *CheckForCurrentAliasPackage() { return 0; }
    virtual BGSScene *GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene *apScene);
    virtual bool UpdateInDialogue(DialogueResponse *, bool);
    virtual BGSDialogueBranch *GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch *apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause *apActorCause);
    virtual ActorCause *GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3 &aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData &arData);
    virtual void AddWornOutfitImpl(BGSOutfit *, bool);
    virtual bool AddWornItem(TESBoundObject *apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry *, TargetEntry *);
    virtual void DoTrap(TrapData &);
    virtual void SetEquipStateLocked(TESBoundObject *apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR *apOldContainer, const TESObjectREFR *apNewContainer, const TESBoundObject *apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance &, const BGSEquipSlot *);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject &, const BGSInventoryItem::Stack &, float, bool *);
    virtual void AddObjecttoContainer(TESBoundObject *, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR *, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster *GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget *GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase *GetTemplateActorBase() { return 0; }
    virtual void SetTemplateActorBase(TESActorBase *) {}
    virtual BSFaceGenNiNode *GetFaceNodeSkinned() { return 0; }
    virtual BSFaceGenNiNode *GetFaceNode() { return GetFaceNodeSkinned(); }
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject *ap3d);
    virtual void InitHavok();
    virtual NiAVObject *Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject *apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY &) const;
    virtual NiAVObject *Get3D() const;
    virtual NiAVObject *Get3D(bool abFirstPerson) const { return Get3D(); }
    virtual NiAVObject *GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const { return true; }
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject *ap3D, BSScrapArray<BSStaticStringT<260> > &arProjectFilenameA) const;
    virtual TESModel *GetTESModel() const;
    virtual TESRace *GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform &arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> &) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString &) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData> &) const;
    virtual void OnHeadInitialized();
protected:
    virtual bool InitNonNPCAnimation(NiNode &arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode &arNodeToTest);
private:
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData &);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
public:
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes() {}
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer *apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool) {}
    virtual void SetObjectReference(TESBoundObject *apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3 &arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A &arDelta, const NiPoint3 &arAngleDelta);
    virtual void SetActionComplete(bool) {}
    virtual void SetMovementComplete(bool) {}
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject *GetCurrent3D() const { return Get3D(); }
    virtual Explosion *IsExplosion() { return 0; }
    virtual const Explosion *IsExplosion() const { return 0; }
    virtual Projectile *IsProjectile() { return 0; }
    virtual const Projectile *IsProjectile() const { return 0; }
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL &) const;
    virtual void DoMoveToHigh() {}
    virtual void TryMoveToMiddleLow() {}
    virtual bool TryChangeSkyCellActorsProcessLevel() { return false; }
    virtual void SetDisplayGeometry(bool) {}
    virtual void TryUpdateActorLastSeenTime() {}
    virtual void SaveGameTest();
    virtual TESObjectCELL *GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL *apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f &, const hkVector4f &);
    virtual BGSDecalGroup *GetDecalGroup() const;
protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
    virtual bool HasKeywordHelper(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
public:
    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
private:
    TESObjectREFR(const TESObjectREFR &aspExtra);
    TESObjectREFR &operator=(const TESObjectREFR &);
protected:
    virtual ~TESObjectREFR();
public:
    static void *operator new(unsigned __int64, void *);
    static void *operator new(unsigned __int64 blocksize) { return MemoryManager::Instance().AllocateAligned(blocksize, 16); }
    static void operator delete(void *, void *);
    static void operator delete(void *ptr) { MemoryManager::Instance().DeallocateAligned(ptr); }
    bool QIsPlayer() const { return this == pPlayerRefr; }
    virtual void InitializeData();
    virtual void ClearData();
    virtual TESForm *CreateDuplicateForm(bool, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *);
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    bool SortsBeforeRef(TESObjectREFR *apRef);
    virtual bool BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    void AddLockChange();
    void SetLastFinishedSequence(const char *apSequenceName);
    void SetNoCollision(bool abNoCollide);
    bool GetNoCollision() const;
    void UpdateCachedAttractFormFlag();
    bool QNoFavorAllowed() const { return CheckInGameFormFlags(16); }
    void SetNoFavorAllowed(bool abVal) { SetInGameFormFlags(16, abVal); }
    bool MoveToEditorLocation(TESForm *apLocationForm, bool abAllowUnloadedMove);
    BGSVoiceType *GetVoiceType() const;
    bool VoiceSoundFunction(BSSoundHandle &arOutHandle, TESTopic *apTopic, Actor *apTarget, const BGSSoundOutput *apOutputModel, const BGSSoundCategory *apCategory);
    TESTopicInfo *GetTopicInfoForPlayerGreeting();
    static void SayToCallBack(void *apRef, bool abSucceeded);
    static void SoundFileCallBack(void *, bool);
    static void AdvanceDialogueMenu();
    void SayForceGoodbyeGreetingToPlayer(TESTopic *, bool, bool);
    void Speak(TESTopic *apTopic, BGSSoundOutput *apOutputModel);
    void DamageObject(const ActorValueInfo *arDamageType, float afDamage, bool abSelfDamage);
    void DamageObject(const BGSDamageType &arDamageType, float afDamage, bool abSelfDamage);
    void DamageObject(float afDamage, bool abSelfDamage);
    virtual bool CheckSaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveInventory(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadInventory(BGSLoadFormBuffer *apLoadGameBuffer);
    bool GeneratePhysicsSaveExtra();
    void SaveHavokData(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadHavokData(BGSLoadFormBuffer *apLoadGameBuffer);
    void MoveHavokSaveData(const NiPoint3 &arNewPos, const NiPoint3 &arNewAng);
    bool SaveAnimation(BGSSaveFormBuffer *apSaveGameBuffer) const;
    bool LoadAnimation(BGSLoadFormBuffer *apLoadGameBuffer);
    void ResetAnimation();
    bool SetSequencePosition(NiControllerManager *apManager, const char *apSequence, float afPosition);
    static void SaveControllerManager(NiControllerManager *apManager, BGSSaveGameBuffer *apSaveGameBuffer, float afTime);
    static bool LoadControllerManager(NiControllerManager *apManager, BGSLoadFormBuffer *apLoadGameBuffer, float afTime);
    static unsigned int GetLightingObjectType(NiAVObject *ap3D);
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateReference(unsigned char aeType, bool abadd);
    virtual ENUM_FORM_ID GetSavedFormType() const;
    static ENUM_FORM_ID GetRefSavedFormTypeForBaseObject(TESBoundObject *apObject);
    static bool IsReferenceFormType(ENUM_FORM_ID aeFormType);
    bool GetObjectNeverFades() const {
        return data.pObjectReference && data.pObjectReference->GetFormType() == ACTI_ID && ((data.pObjectReference->GetFormFlags() & 0x40) ? true : false);
    }
    bool GetDroppedRef() const;
    void SetDroppedRef(bool abVal);
    bool GetCenterOnCreation() const;
    void SetCenterOnCreation(bool abVal);
    bool GetCastShadows() const;
    void SetCastShadows(bool abVal);
    bool GetNeverFades() const;
    void SetNeverFades(bool abVal);
    bool GetVolumetric() const;
    void SetVolumetric(bool abVal);
    bool GetMotionBlur() const;
    void SetMotionBlur(bool abVal);
    bool GetEditorDead() const;
    void SetEditorDead(bool abVal);
    bool GetEditorUnconscious() const;
    void SetEditorUnconscious(bool abVal);
    virtual bool GetDangerous() const;
    virtual bool GetObstacle() const;
    virtual void SetDelete(bool abDeleted);
    virtual bool IsWater() const;
    bool IsSpline() const;
    bool IsCurrentRecipient() const;
    bool IsProceduralWater() const;
    bool IsLODWater() const;
    bool IsDecalRef() const;
    BGSTextureSet *GetDecalTextureSet() const;
    void UpdateDecal();
    void RemoveDecal();
    void ApplyDecal();
    virtual bool GetOnLocalMap() const;
    virtual void SetOnLocalMap(bool abShown);
    bool GetInaccessible() const;
    void SetInaccessible(bool abVal);
    bool GetIsHiddenDoor();
    void SetIsHiddenDoor(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    void SetIgnoredBySandbox(bool abVal);
    void SetLODRespectsEnableState(bool abValue);
    bool QLODRespectsEnableState() const {
        return data.pObjectReference && data.pObjectReference->GetFormType() == STAT_ID && ((GetFormFlags() & 0x100) ? true : false);
    }
    bool GetCanHaveOwner() const;
    bool GetTargeted();
    void SetTargeted(bool abVal);
    bool GetBypassHavokSettleOnLoad() const;
    void SetBypassHavokSettleOnLoad(bool abVal);
    bool MustBeVisibleDistant();
    bool GetVisibleDistant() const;
    void SetVisibleDistant(bool abVal);
    bool QVisibleDistantNonTree() const { return GetVisibleDistant(); }
    virtual bool GetMustUpdate() const { return GetObjectReference()->GetMustUpdate(); }
    bool GetNoLandLighting() const { return CheckFormFlags(0x20000); }
    bool GetNoWaterLighting() const { return CheckFormFlags(0x100); }
    bool QIsGroundPiece() const { return CheckFormFlags(0x10); }
    void SetIsGroundPiece(bool abValue);
    bool GetMinUseDoor() const;
    bool HasTemp3D();
    void SetHasTemp3D(bool abVal);
    bool IsCellLoaded() const;
    bool IsCellAttached() const;
    bool GetRefPersists() const;
    bool GetPersistFlagValue() const;
    bool GetTemporarilyPersistent() const;
    bool GetPermanentlyPersistent() const;
    void SetRefPersists(bool abVal);
    bool MustRefPersist(bool abCheckUserList);
    bool GetRefOriginalPersistent() const { return CheckInGameFormFlags(64); }
    void SetRefOriginalPersistent(bool abVal) { SetInGameFormFlags(64, abVal); }
    bool GetRefPermanentlyDeleted() const { return CheckInGameFormFlags(128); }
    void SetRefPermanentlyDeleted(bool abVal) { SetInGameFormFlags(128, abVal); }
    void RemoveParentsFromPersistentChildren();
    bool IsPromoted() const;
    static bool IsSelectableRef(TESObjectREFR *apRef, __int64 aiFilterData);
    static bool IsSelectableJailRef(TESObjectREFR *, __int64);
    static bool IsRefInWorldspace(TESObjectREFR *apRef, __int64 aiFilterData);
    static bool IsRefInExterior(TESObjectREFR *, __int64);
    static bool CanBeActivateParent(TESObjectREFR *apRef, __int64 aiFilterData);
    static bool CanBeEnableParent(TESObjectREFR *apRef, __int64 aiFilterData);
    static bool IsRefType(TESObjectREFR *apRef, __int64 aiFilterData);
    static bool IsNonContainerRef(TESObjectREFR *, __int64);
    static bool IsContainerRef(TESObjectREFR *, __int64);
    static bool IsInventoriedRef(TESObjectREFR *, __int64);
    static bool IsActorRef(TESObjectREFR *, __int64);
    static bool IsNotMultiBoundRef(TESObjectREFR *, __int64);
    static bool IsWaterRef(TESObjectREFR *, __int64);
    static bool IsNotWaterRef(TESObjectREFR *apRef, __int64 aiFilterData);
    bool IsMultiBoundRef() { return data.pObjectReference == pBoundMarker || data.pObjectReference == pRoomMarker; }
    static bool IsMultiBoundRef(TESObjectREFR *apRef, __int64 aiFilterData);
    static bool IsLight(TESObjectREFR *apRef, __int64) { return apRef->data.pObjectReference ? apRef->data.pObjectReference->GetFormType() == LIGH_ID : false; }
    void CheckAnimsNeedTransformUpdates(BSFadeNode &arRoot) const;
    static bool HasTimeControllers(NiAVObject *ap3D, bool abExcludeManagerControlled);
    static bool IsHavokStillActive(NiAVObject *ap3D);
    static void HavokActivateCallback(NiAVObject *ap3D);
    static void HavokDeactivateCallback(NiAVObject *ap3D);
    bool GetQuestObject() const;
    bool HasQuestObject() const;
    bool HasAliasedObject() const;
    bool HasNonStartsEnabledAlias() const;
    BIPED_OBJECT GetShieldObject();
    BIPED_OBJECT GetPipboyObject();
    BIPED_OBJECT GetBodyObject();
    static bool AddAddonNodes(NiNode *apNode);
    static bool AddMasterParticleAddonNodes(NiNode *apNode, bool abUsePosAdjust);
    static bool RemoveMasterParticleAddonNodes(NiNode *apNode);
    static bool RemoveAddonNodes(NiNode *apNode);
    static void DetachAddonNodes(NiNode *apNode);
    static bool RemoveSounds(NiNode *apNode);
    static bool HasAddonNodes(NiNode *apNode);
    static bool HasAddonFlags(NiNode *apNode);
    static void RandomizeAddons(NiAVObject *apObj, float afPhase);
    static void CullAddonNodes(NiNode *apNode, bool abCull);
    static void ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff);
    bool GetOriginalOpenByDefaultState();
    const BGSLocalizedString &GetMapNameForLocation() const;
    NiAVObject *GetActorBone(NiAVObject *apRoot, BSFixedString &apSearch);
    NiAVObject *GetActorBone(NiAVObject *apRoot, const char *apSearch);
    NiAVObject *GetLookAtNode() const;
    virtual const TESObjectREFR *IsReference() const { return this; }
    virtual TESObjectREFR *IsReference() { return this; }
    bool Is3DCritical() const;
    bool IsWorkshopNPC() const;
    bool HasKeywordDirect(const BGSKeyword *apKeyword) const { return HasKeyword(apKeyword, 0); }
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
    bool HasEffectKeyword(BGSKeyword *apKeyword);
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword *> &arOutKeywordA, const TBO_InstanceData *apData) const;
    void AddKeyword(const BGSKeyword *apKeyword);
    void RemoveKeyword(const BGSKeyword *apKeyword);
    void ModifyKeyword(const BGSKeyword *apKeyword, bool aAddKeyword);
    void PostKeywordsModified();
    void SetAttractionActive(BGSKeyword *apKeyword, bool abActive);
    const BGSKeyword *CheckKeywordAttraction(const TESObjectREFR &arCheckRef) const;
    bool IsSkyMarker() const { return IsMarker() && ((GetFormFlags() & 0x2000) ? true : false); }
    bool IsFlightAvoidanceArea() const;
    bool IsDragonLandMarker() const;
    bool IsDragonCrashMarker() const;
    ExtraDataList &QExtra() { return *spExtraList.GetPtr(); }
    const ExtraDataList &QExtra() const { return *spExtraList.GetPtr(); }
    BSExtraData *GetExtraData(unsigned char aType) const { return QExtra().GetExtraData(aType); }
    bool QHasExtra(unsigned char aType) const { return QExtra().HasExtra(aType); }
    void SetExtra(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtraList) { spExtraList = aspExtraList; }
    void SetExtra(ExtraDataList *apExtraList) { spExtraList = apExtraList; }
    bool QIsUpright() const;
    bool HasUsedMarker() const;
    bool GetMarkerUsed(unsigned int aiMarkerIndex, bool abIgnoreReservations);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int aiMarkerIndex, bool abIgnoreReservations) const;
    bool SetMarkerUsed(unsigned int aiMarkerIndex, Actor &arActor, bool abVal, bool abIgnoreReservations);
    bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor *apActor, bool abVal, bool abAllowOverwriting);
    bool HasFreeMarker(bool abIgnoreReservations);
    unsigned int GetFirstFreeMarkerIndex(const Actor *apActorC, bool abIgnoreReservations);
    unsigned int SetFirstFreeMarkerUsed(Actor &arActor, bool abIgnoreReservations);
    unsigned int SetFirstFreeMarkerReserved(Actor *apActor, bool abIgnoreReservations);
    bool AllMarkerUsersInteracting();
    TESObjectREFR *GetWorldLocationMarkerRef() const;
    bool HasUsersOtherThan(Actor *apOtherThanThis, bool abIgnoreReservations) const;
    void FreeUpAllMarkers();
    bool HasInteraction() const { return QExtra().HasExtra(EXTRA_ACTOR_INTERACTION); }
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &arspOut) const;
    ExtraInteraction *GetInteractionExtra() const;
    template <class Functor>
    void ForEachInteraction(Functor aFunc) const {
        ExtraInteraction *pinteractionExtra = GetInteractionExtra();
        if (pinteractionExtra)
            pinteractionExtra->ForEach(aFunc);
    }
    bool IsFurniture() const;
    bool IsPerch() const;
    void SetRadioStation(float afVal);
    float GetRadioStation() const;
    void SetRadioIgnoreDistance(bool abVal);
    bool GetRadioIgnoreDistance() const;
    void SetRadioMinWeakSignalDistance(float afVal);
    float GetRadioMinWeakSignalDistance() const;
    void SetRadioMaxWeakSignalDistance(float afVal);
    float GetRadioMaxWeakSignalDistance() const;
    bool GetTransmitterData(RADIO_DATA &arOutData) const;
    void MakeTransmitterRepeater(TESObjectREFR *apTransmitterToRepeat, float aInnerRadius, float aOuterRadius, bool aUnlimitedRange);
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData &arOutData) const;
    bool GetBaseReceiverData(TESObjectACTIDefs::RadioReceiverData &arOutData) const;
    void MakeReceiver(float aFreq, float aVolume, BGSSoundOutput *apOutputOverride, bool aActive, bool aNoStatic);
    bool SetReceiverActive(bool abActive);
    bool GetReceiverActive();
    bool SetReceiverFrequency(float afFreq);
    float GetReceiverFrequency();
    bool SetReceiverVolume(float afVolume);
    float GetReceiverVolume();
    void AddAnimSound(const BSFixedString &arSoundKey, const BSFixedString &arNodeName, unsigned int aDescriptorID);
    void RemoveAnimSound(const BSFixedString &arSoundKey);
    void StartSavedAnimSounds();
    void PlayWeaponFireSounds();
    void DisableInputForPlayer(const char *astrDisableReason, unsigned int auiDisableFlags);
    void ReenableInputForPlayer();
    float GetCurrentCharge() const;
    void SetCurrentCharge(float afVal);
    void SaveRagDollData();
    void RestoreRagDollData(RagDollData *pragdata);
    float GetHealth() const;
    void SetHealth(float afVal);
    float GetItemHealthPercent() const;
    float GetRadius() const;
    void SetRadius(float afVal);
    float GetFOV() const;
    void SetFOV(float afVal);
    float GetFade(float afFade) const;
    void SetFade(float afVal);
    float GetEndDistanceCap() const;
    void SetEndDistanceCap(float afVal);
    float GetShadowDepthBias() const;
    void SetShadowDepthBias(float afVal);
    float GetLightSpotNearClip() const;
    void SetLightSpotNearClip(float afVal);
    float GetLightVolumetricIntensity() const;
    void SetLightVolumetricIntensity(float afVal);
    float GetTimeLeft();
    void SetTimeLeft(float afVal);
    TESForm *GetOwner() const;
    TESNPC *GetOwnerAsNPC() const;
    TESFaction *GetOwnerAsFaction() const;
    TESForm *GetOwnerRawForm() const;
    TESGlobal *GetOwnershipGlobal();
    int GetOwnershipRank();
    bool GetHasOwner() const;
    void SetOwner(TESForm *apOwner);
    void SetGlobal(TESGlobal *apGlobal);
    void SetRank(int aiRank);
    void RemoveOwner();
    BGSEncounterZone *GetEncounterZone() const;
    BGSEncounterZone *GetLocationEncounterZone() const;
    void SetEncounterZone(BGSEncounterZone *apZone);
    void AddQuestAlias(TESQuest *apQuest, const BGSRefAlias *apAlias, const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apPackArrayA);
    void RemoveQuestAlias(const BGSRefAlias *apRefAlias);
    void AddAliasInventory(TESContainer *apContainer, TESQuest *apQuest, unsigned int auiAliasID);
    bool HasAlias() const;
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor &arkFunctor) const;
    short GetCalcLevel() const;
    unsigned short GetCalcLevel(bool abAllowShift) const;
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE aeType);
    void SetSceneDialogueActionsComplete();
    void SetSayToTopicInfo(DialogueItem *apItem, const BGSSoundOutput *apSoundoutput, const BGSSoundCategory *apCategory);
    DialogueItem *GetSayToDialogueItem() { return spExtraList->GetExtraSayToTopicDialogueItem(); }
    void SetSayToTopic(TESTopic *apTopic);
    TESTopic *GetSayToTopic() { return spExtraList->GetExtraSayToTopic(); }
    bool IsAnOwner(const Actor *apTestOwner, bool abUseFaction, bool abRequiresOwner) const;
    int GetValue() const;
    DoorTeleportData *AddTeleport();
    void RemoveTeleport();
    DoorTeleportData *GetTeleport() const;
    const NiPoint3 &GetLinkedDoorTeleportPosition();
    const NiPoint3 &GetLinkedDoorTeleportRotation();
    MapMarkerData *GetMapMarkerData();
    const char *GetMapMarkerName();
    REFR_LOCK *AddLock();
    void RemoveLock();
    REFR_LOCK *GetLock() const;
    REFR_LOCK *GetMyLock() const;
    int GetLockLevel();
    void UnLock();
    void Lock();
    const ExtraLock *GetExtraLock() const;
    ExtraLock *GetExtraLock();
    bool IsLeveledCreature() const;
    bool HasLeveledCreatureCalced() const;
    void SetLeveledCreature(TESActorBase *apOriginalBase, TESActorBase **appTemplateA);
    void InitFromLeveledItemBase();
    void CalcLooseModRank();
    bool IsValidLeveledItemBase(const TESLevItem &arItem) const;
    float GetRawScale() const { return static_cast<float>(usRefScale) * 0.01f; }
    void SetRefScaleWithoutAffecting3D(float afScale) { usRefScale = ConvertScale(afScale); }
    float GetScale() const;
    void SetScale(float afNewscale);
    unsigned short ConvertScale(float afScale) const {
        float fscale = afScale * 100.0f;
        int iscale = static_cast<int>(fscale);
        return iscale + (fscale - iscale >= 0.5f);
    }
    float ConvertScale(unsigned short ausScale) const { return ausScale * 0.01f; }
    void EnsureStartingPosition();
    bool CanBeMoved();
    bool IsDynamic() const;
    bool GetLight(REFR_LIGHT &arLightOut) const;
    bool HasLight() const;
    void SetLight(NiLight *pLight, BSLight *pBSLight);
    void SetLightState(NiAVObject *apObj, bool abStateOn);
    bool GetSpellEffectLight(REFR_LIGHT &arLightData) const;
    bool HasSpellEffectLight() const;
    void SetSpellEffectLight(NiLight *pLight);
    void AddLight();
    void RemoveLight(bool abMagic);
    unsigned int GetActionFlag();
    bool GetAction(OBJECT_ACTION type) const;
    void RunActions();
    void SetActionFlag(OBJECT_ACTION type);
    void SetAction(OBJECT_ACTION type);
    void ClearAction(OBJECT_ACTION type);
    void SetActionRef(TESObjectREFR *apRefIn);
    void SetActionAndRef(OBJECT_ACTION aeType, TESObjectREFR *apRefIn);
    TESObjectREFR *GetActionRef();
    void AddReferenceItem(TESObjectREFR *apObject, int aiNumber);
    void AddBoundObjectItem(TESBoundObject *apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, TESObjectREFR *apOldContainer);
    void RemoveStolenItems(TESObjectREFR *apOtherContainer);
    void UniqueIDUpdate(TESObjectREFR *apDroppedRef, int aiNumberDropped) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropItemIntoWorld(TESBoundObject *apObject, int ainumber, TESObjectREFR *apCreatedRef, const NiPoint3 *apPoint, const NiPoint3 *apRotate, ExtraDataList *apExtra);
    unsigned int GetGoldAmount() const;
    void PayGoldToContainer(TESObjectREFR *apRef, int aiAmount);
    void RemoveOutfitItems(BGSOutfit *apOutfit);
    void RemoveAllOutfitItems();
    bool HasOutfitItems(BGSOutfit *apOutfit);
    void AddWornOutfit(BGSOutfit *apOutfit, bool abQueueItem);
    bool WearingObject(TESBoundObject *apObject, unsigned int *apuiStackIndex) const;
    bool HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const;
    void RegisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event> *apSink);
    void UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event> *apSink);
    const char *GetInventoryDisplayFullName(TESBoundObject *apObject, unsigned int auiStackID) const;
    void FindAndWriteStackDataForInventoryItem(BGSInventoryItem::StackDataCompareFunctor &arCompareFunc, BGSInventoryItem::StackDataWriteFunctor &arWriteFunc, bool abAlwaysContinue);
    void FindAndWriteStackDataForInventoryItem(TESBoundObject *apObject, BGSInventoryItem::StackDataCompareFunctor &arCompareFunc, BGSInventoryItem::StackDataWriteFunctor &arWriteFunc, bool (*apfObjCompFn)(TESBoundObject *, TESBoundObject *), bool abAlwaysContinue);
    unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const;
    int GetInventoryCount(bool abPlayableCount, bool abEquippedCount) const;
    unsigned int GetInventoryItemCount() const;
    bool CanUnequipObject(const BGSObjectInstance &arObject, const BGSEquipSlot *apEquipSlot) const;
    bool IsObjectStackEquipped(TESBoundObject *apObject, unsigned int auiStackID) const;
    unsigned short FindNextUniqueID() const;
    void SendContainerChangedEvent(const ExtraDataList *apExtra, TESObjectREFR *apOldContainer, const TESObjectREFR *apNewContainer, TESBoundObject *apBaseObject, int aiCount) const;
    void AddTemporaryInventoryItem(BGSInventoryItem &arItem);
    void AddInventoryItem(TESBoundObject *apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, unsigned int auiCount, TESObjectREFR *apOldContainer, const INSTANCE_FILTER *apInstanceFilter, const TESObjectREFR *apOverrideRef);
    void RemoveTemporaryInventoryItems();
    bool RemoveInventoryRef(TESObjectREFR *apRemoveRef, TESObjectREFR *apAddToCont, bool abDropInWorld);
    bool HasInventoryChanges() const { return pInventoryList != 0; }
    bool MakeInventoryChanges();
    void RemoveInventoryChanges();
    void CopyInventoryList(TESObjectREFR *apCopyTargetREFR, bool abClearFirst, bool abWorn) const;
    void CopyInventoryList(BGSInventoryList &arCopyTarget, bool abWorn) const;
    void AddCalcedObjectsToInventory(const BSScrapArray<CALCED_OBJECT> &arObjects, bool abSilent, TESForm *apLevItemSource);
    void AddObjectsAsLeveledItem(const BSScrapArray<CALCED_OBJECT> &arObjects, int aiLevItemFormID, BGSOutfit *apOutfit);
    void InitLeveledItems();
    void RemoveAllFromLeveledItem(TESForm *apLeveledItem);
    bool InitInventoryIfRequired(bool abIgnoreContainerExtraData);
    void InitScripts();
    void InitWorn(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBipedAnim);
    void InitFavorites(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBipedAnim, ENUM_FORM_ID aeFormType);
    void InitFromContainerExtra();
    void SetItemOwnership(TESBoundObject *apObject, unsigned int auiStackID, TESForm *apOwner);
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOriginalRef, bool abOverwrite, TESForm *apSpecificForm);
    unsigned int FindInventoryItemIndex(TESBoundObject *apObject) const;
    const BGSInventoryItem *GetInventoryItemAt(unsigned int auiIndex) const;
    const BGSInventoryItem *GetInventoryItem(const TESBoundObject *apObject) const;
    unsigned int GetInventoryItemStack(const BGSObjectInstance &arObject) const;
    bool HasInventoryItem(const BGSObjectInstance &arObject) const;
    TBO_InstanceData *GetInventoryItemInstanceData(TESBoundObject *apObject, unsigned int auiStackID) const;
    int GetInventoryValue() const;
    void NotifyInventoryItemAdded(TESBoundObject *apObject);
    void NotifyInventoryItemRemoved(TESBoundObject *apObject);
    BGSObjectInstance GetEquippedObject(TESBoundObject *apObject) const;
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const;
    const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const;
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot *apEquipSlot) const;
    void InitDefaultWorn(bool abWeapon, bool abAllowChanges);
    void RemoveDefaultLeveledItems() {
        if (pInventoryList)
            pInventoryList->RemoveDefaultLeveledItems();
    }
    void RemoveAllItems(TESObjectREFR *apOtherContainer, ITEM_REMOVE_REASON aeReason);
    TESBoundObject *RemoveMostValuableItem(TESObjectREFR *apOtherContainer, bool abOwner, BGSKeyword *apIgnoreKeyword, bool abDog);
    void LoadObjectArray(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBipedAnim, BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> &arObjectArray);
    void FixDisplayedHeadParts(BSFaceGenNiNode *apFaceNode, bool abAllowDismembered, bool abEnableAllSegments);
    void SetTorchTimer(float afTime) const;
    BGSObjectInstanceT<TESObjectARMO> GetBestArmor(BIPED_OBJECT aeBodyPart, bool abUseCanNotWear) const;
    TESAmmo *GetBestAmmo(unsigned int *apuiCount) const;
    BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeType, WEAPON_TYPE aeWeaponType, bool abUseCanNotWear, float *apfScore) const;
    TESObjectLIGH *GetBestLight() const;
    unsigned int GetKeywordItemCount(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly, BSScrapArray<TESForm *> *apOutObjects) const;
    bool WornHasKeyword(BGSKeyword *apKeyword) const;
    bool GetItemCount(unsigned int &arRetVal, TESForm *apItem, bool abCountComponents);
    void GetComponentItems(BGSComponent *apComponent, BSScrapArray<TESForm *> &arOutObjects) const;
    unsigned int GetComponentItemCount(BGSComponent *apComponent, bool abCountComponents) const;
    float GetWeightInContainer();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo &arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo &arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo &arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo &arInfo, float afDelta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo, float afDelta);
    virtual void RestoreActorValue(const ActorValueInfo &arInfo, float afAmount);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo) const;
    TESContainer *HasContainer() const;
    // Calls arFunctor(item) for what the reference has in its inventory, or for what its base object contains when it has no inventory of its own.
    template <class Functor>
    void ForEachInventoryItem(Functor &arFunctor, bool abSkipIfOriginalContainer = false) const {
        if (HasInventoryChanges()) {
            QInventoryList()->ForEach(arFunctor);
        } else if (!abSkipIfOriginalContainer) {
            TESContainer *pcontainer = HasContainer();
            if (pcontainer) {
                BGSInventoryItem &ritem = BGSInventoryItem::GetScratchItem();
                pcontainer->ForEachContainerObject([&](ContainerObject *apContObj) -> BSContainer::ForEachResult {
                    BSContainer::ForEachResult eresult = BSContainer::Continue;
                    if (apContObj) {
                        ritem.SetBaseObject(apContObj->pObj, BSMAX(1u, static_cast<unsigned int>(apContObj->i_count)));
                        eresult = arFunctor(ritem);
                    }
                    return eresult;
                });
            }
        }
    }

    // Calls arFunctor(item) for what the reference has in its inventory, or for what its base object contains when it has no inventory of its own.
    template <class Functor>
    void ForEachInventoryItem(const Functor &arFunctor, bool abSkipIfOriginalContainer = false) const {
        if (HasInventoryChanges()) {
            QInventoryList()->ForEach(arFunctor);
        } else if (!abSkipIfOriginalContainer) {
            TESContainer *pcontainer = HasContainer();
            if (pcontainer) {
                BGSInventoryItem &ritem = BGSInventoryItem::GetScratchItem();
                pcontainer->ForEachContainerObject([&](ContainerObject *apContObj) -> BSContainer::ForEachResult {
                    BSContainer::ForEachResult eresult = BSContainer::Continue;
                    if (apContObj) {
                        ritem.SetBaseObject(apContObj->pObj, BSMAX(1u, static_cast<unsigned int>(apContObj->i_count)));
                        eresult = arFunctor(ritem);
                    }
                    return eresult;
                });
            }
        }
    }

    template <class Functor>
    void ForEachEquippedItem(Functor &arFunctor) const {
        if (HasInventoryChanges()) {
            QInventoryList()->ForEach([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                return arItem.IsEquipped(0) ? arFunctor(arItem) : BSContainer::Continue;
            });
        }
    }

    template <class Functor>
    void ForEachEquippedItem(const Functor &arFunctor) const {
        if (HasInventoryChanges()) {
            QInventoryList()->ForEach([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                return arItem.IsEquipped(0) ? arFunctor(arItem) : BSContainer::Continue;
            });
        }
    }
    void AddAliasContainerToInventory(TESContainer *apCont, TESQuest *apQuest, unsigned int auiAliasID);
    void RemoveNonAliasInventoryItems();
    int MultiBoundCollectObjects(TESObjectCELL *);
    bool QBoundInsideMultibound(const BSMultiBound *apBound) const;
    bool QCenterInsideMultibound(const BSMultiBound *apBound) const;
    static bool QVerticesInsideMultiboundRecurse(NiAVObject *apObject, BSMultiBound *apMulti, bool &abFoundGeom, bool abAllVertices);
    bool QVerticesInsideMultibound(BSMultiBound *apBound, bool abAllVertices);
    bool QWithinMultibound(BSMultiBound *apBound, bool abAllVertices);
    bool CanCollectObject() const;
    bool UsesStaticVisibility(bool *apbOutHasAnims) const;
    void RegisterWithPrecomputedVisibility() const;
    void UnregisterFromPrecomputedVisibility() const;
    bool InvalidatesPreCalcDataForCell(TESObjectCELL *apCell) const;
    MultiBoundMarkerData *GetMultiBoundData();
    const NiPoint3 &GetMultiBoundHalfExtent();
    static BSMultiBound *GetMultiBound(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void FreeMultiBound();
    static BSMultiBoundRoom *GetMultiBoundRoom(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void FreeMultiBoundRoom();
    TESObjectREFR *GetMultiBoundRef() const;
    void SetMultiBoundRef(TESObjectREFR *apRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetSpawnContainer() const;
    void SetSpawnContainer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahCont);
    BGSLocationRefType *GetBaseLocationRefType() const;
    template <class Functor>
    void ForEachLocRefType(const Functor &arFunc) {
        BGSLocationRefType *plrt = GetBaseLocationRefType();
        if (!plrt || arFunc(plrt) == BSContainer::Continue)
            spExtraList->ForEachLocRefType(arFunc);
    }
    BGSLocationRefType *GetFirstLocationRefType() const;
    bool HasLocationRefType(BGSLocationRefType *apType) const;
    const BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> *GetLocRefTypeArray() const;
    void DrawLocRefTypeMarker(bool);
    static void CleanUpNewSpecialRef(TESObjectREFR &arRef);
    bool CheckUsesExternalEmittance();
    TESForm *GetEmittanceSource();
    void SetEmittanceSource(TESForm *apSource);
    TESObjectREFR *GetRandomTeleportMarker() const;
    void SetRandomTeleportMarker(TESObjectREFR *apMarker);
    bool AreRefLinksCircular();
    TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword) const;
    void SetLinkedRef(TESObjectREFR *apRef, BGSKeyword *apKeyword);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAcousticParent() const;
    void SetAcousticParent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aParentSpace);
    bool CheckActivateParentLoop();
    bool IsActivatingChildren();
    void InitChildActivates(TESObjectREFR *apActionRef);
    bool UpdateChildActivates();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetEnableStateParent() const;
    void SetEnableStateParent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahParent, bool abRemoveFromOldParent);
    bool GetEnableStateInverse() const;
    void SetEnableStateInverse(bool abVal);
    bool CheckEnableParentLoop();
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetEnableStateChildList();
    void UpdateEnableStateChildrenFlagsRecursive();
    void AttachToParentRef3D();
    void DetachFromParentRef3D();
    void AttachAllChildRef3D();
    void DetachAllChildRef3D();
    void StoreRefAttachNodeInitialPosition();
    void UpdateChildMarkerPositions();
    static void SetDroppedItemData(TESObjectREFR *apDropper, TESObjectREFR *apDroppedItem);
    void DropAddOn3DReplacement(NiAVObject *ap3d);
    TESWorldSpace *GetPackageStartLocationWorld();
    TESObjectCELL *GetPackageStartLocationInteriorCell();
    const NiPoint3 &GetPackageStartLocationCoord();
    void SetPackageStartLocation(TESWorldSpace *apWorld, TESObjectCELL *apIntCell, const NiPoint3 &aPt, float afzrotation);
    void QuickRelease(MagicItem *apSpell, TESObjectREFR *apTarget, TESBoundObject *apSource);
    void QuickRelease(const MagicUtilities::QuickReleaseParameters &arParams);
    bool GetVATStarget();
    static void FilteredAddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
    static void InitModHavok(bhkWorld *, NiAVObject *, const BGSObjectInstanceExtra *, bool);
    void InitModHavok(NiAVObject *apRoot);
    void ReleaseTriggers();
    unsigned int GetObjectsInZone();
    bool CheckAndAddHavokChangeFlag(NiAVObject *);
    bool Is3DHighPriority();
    void AdjustQueuePriority(IO_TASK_PRIORITY &aerPriority);
    void QueueEmbeddedWeapons(TESModelDB::TESQueuedHandles &arQueue, BSModelDB::DBTraits::ArgsType &arArgs);
    void AttachEmbeddedWeapons(NiAVObject *apRef3D);
    void AttachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D);
    void DetachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D);
    void Set3DSimple(NiAVObject *ap3D, bool abQueue3DTasks);
    void Set3DVerySimple(NiAVObject *ap3D);
    bool TracksLoadEvents() const;
    void PostAttach(bool abAnimCallback);
    bool Get3D(BSScrapArray<NiAVObject *> &ar3DA) const;
    void AddModelHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&aHandle) {
        if (pLoadedData)
            pLoadedData->HandleList.Add(std::move(aHandle));
    }
    void ClearModelHandles() {
        if (pLoadedData)
            pLoadedData->HandleList.Clear();
    }
    void RemoveModelHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &);
    bool Has3D() const { return pLoadedData != 0; }
    void SetLoadedDataFlag(unsigned int aiFlag, bool abValue) {
        if (pLoadedData) {
            if (abValue)
                pLoadedData->iFlags |= aiFlag;
            else
                pLoadedData->iFlags &= ~aiFlag;
        }
    }
    bool GetLoadedDataFlag(unsigned int aiFlag) const { return pLoadedData ? pLoadedData->GetFlag(aiFlag) : false; }
    static void SetBackgroundLoadingRef(TESObjectREFR *apRef, NiAVObject *ap3D) {
        pBackgroundLoadingRef = apRef;
        pBackgroundLoading3D = ap3D;
    }
    static void ClearBackgroundLoadingRef() {
        pBackgroundLoadingRef = 0;
        pBackgroundLoading3D = 0;
    }
    static TESObjectREFR *GetBackgroundLoadingRef() { return pBackgroundLoadingRef; }
    static NiAVObject *GetBackgroundLoading3D() { return pBackgroundLoading3D; }
    bool GetRefSearchForLights() const { return pLoadedData ? ((pLoadedData->iFlags & 0x4000) ? true : false) : false; }
    void SetRefSearchForLights(bool abVal) {
        if (pLoadedData) {
            if (abVal)
                pLoadedData->iFlags |= 0x4000;
            else
                pLoadedData->iFlags &= ~0x4000;
        }
    }
    void InitHavokForPlaceableWater();
    void InitHavokForPrimitiveTrigger();
    void InitHavokForCollisionObject();
    void InitHavokForAcousticSpace();
    void InitHavokForWaterfall();
    void AddCurrentToIntersectingWater();
    virtual bool GetRandomAnim() const;
    void UpdateReference3D();
    void UpdateReference3DStencilRef();
    void UnClone3D(TESObjectREFR *);
    bool ReplaceModel();
    bool GetHasMandatoryAnimUpdate() const;
    unsigned int GetModelLength() const;
    const char *GetModel() const;
    float GetModelBoundSize() const;
    float GetModelBoundXYSize() const;
    float GetModelBoundHeight() const;
    static TESObjectREFR *FindReferenceFor3D(NiAVObject *apAVObjectIn);
    static bool ShouldAttachLightsFor3D(NiAVObject *apAVObjectIn);
    void SetOrientation(const NiMatrix3 &arRot);
    void SetOrientationSlow(const NiMatrix3 &arRot);
    NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
    void GetTransform(NiTransform &arOutTransform) const;
    static NiPoint3 GetBoundMax(NiAVObject *apObj);
    NiPoint3 &GetBoundCenter(NiPoint3 &arBoundCenter) const;
    NiPoint3 &GetObjectCenter(NiPoint3 &arObjectCenter) const;
    const BSAnimationUpdateData &SetupAnimationUpdateDataForReference(BSAnimationUpdateData &arUpdateData);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event &, BSTEventSource<BGSInventoryListEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSActiveGraphIfInactiveEvent &, BSTEventSource<BSActiveGraphIfInactiveEvent> *);
    bool IsLocationInsidePrimitive(const NiPoint3 &arLocation) const;
protected:
    void InitAnimation();
    bool InitKFAnimation(NiNode &arNodeForAnim);
    bool IsEditorMarker() const;
    bool UpdateWeaponAnimations(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBipedAnim, const BSAnimationUpdateData &arUpdateData);
    void ReleaseAllAnimSounds();
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> &arNodesToAnimate) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &aspAnimGraph);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arspNewAnimGraphMgr, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arspOldAnimGraphMgr);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool abAllowWhileLoading);
    static void SetPlayerRefr(TESObjectREFR *apPlayer) { pPlayerRefr = apPlayer; }
private:
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &arspAnimGraph);
    virtual void DoFailedToLoadGraph() const;
    bool GetAnimationGraphPath(const NiAVObject &ar3D, BSStaticStringT<260> &arstrPath) const;
    bool IsAnimationGraphInactive();
    void TalkingSequenceStart();
    void TalkingSequenceUpdate();
    void TalkingSequenceStop();
public:
    void UpdateAnimation();
    void UpdateAnimation_Controllers(float afDelta);
    void UpdateAnimation_GraphManager(float afDelta);
    void SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance &arDeathObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath, BGSBodyPartDefs::LIMB_ENUM aeLastHitLimb, bool abExplodedLimb, const BSFixedString &arSeverRoot, float afOffset);
    void SetLimbRemoved(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved);
    bool GetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void SetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    bool GetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    BGSBodyPartDefs::CAUSE_OF_DEATH GetCauseofDeath();
    TESForm *GetDeathObject();
    BGSBodyPartDefs::LIMB_ENUM GetLastHitLimb();
    void AttachTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex);
    void RemoveTorch(BGSEquipIndex);
    void AttachAmmo(TESAmmo *apAmmo, BGSEquipIndex aEquipIndex);
    void RemoveAmmo(BGSEquipIndex aEquipIndex);
    void UpdateMultiBoundPrimitive();
    float GetPrimitiveAlpha() const;
    void RebuildBendableSpline(bool abCreatePhysics, NiAVObject *apObj);
    void GetSplineGenerationParams(BSProceduralGeometry::BendableSpline::GenerationParams &arParams);
    bool GetIsOfType(TESBoundObject *apObj);
    virtual void SetAltered(bool altered);
    virtual const char *GetFormEditorID() const;
    virtual void GetFormDetailedString(char *apDest, unsigned int auiSize) const;
    void SetTextData(BGSMessage *apDisplayName, TESQuest *apOwnerQuest, unsigned int auiInstanceID);
    const char *GetDisplayFullName();
    bool HasDisplayFullName() const;
    bool GetActivateText(BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    static bool IsAshPile(const TESForm &arForm);
    const char *GetBaseFullName() const;
    TESBoundObject *GetObjectReference() const { return data.pObjectReference; }
    const NiPoint3A &GetAngleOnReference() const { return data.Angle; }
    const NiPoint3A &GetLocationOnReference() const { return data.Location; }
    TESBoundObject *GetOriginalObjectReference() const;
    BGSWorldLocation GetWorldLocation() const;
    void SetAngleOnReference(const NiPoint3 &arPoint);
    void SetAngleOnReferenceX(float afx);
    void SetAngleOnReferenceY(float afy);
    void SetAngleOnReferenceZ(float afz);
    void SetLocationOnReference(const NiPoint3 &arPoint);
    void SetLocationOnReferenceZ(float afZ);
    void SetLocationOnReferenceX(float afX);
    void SetLocationOnReferenceY(float afY);
    void SetLocationOnReferenceSimple(const NiPoint3 &arPoint) {
        data.Location.x = arPoint.x;
        data.Location.y = arPoint.y;
        data.Location.z = arPoint.z;
    }
    void SetLocationOnReferenceSimple(const NiPoint3A &arPoint) { data.Location = arPoint; }
    bool BuildPathToTarget(TESObjectREFR *apTargetRef, TeleportPath *apOutResultPath, bool abIgnoreLocks, bool abUseStraightLinePathing);
    bool IsActivationBlocked() const;
    int GetCount() const { return spExtraList->GetCount(); }
    bool ActivateRef(TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount, bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);
    COMMAND_REFUSAL_TYPE CalculateWouldDoFavor(Actor *apActor);
    static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior, TESWorldSpace *apWorld);
    void Enable(bool aResetInventory);
    static bool GetDistant3DDataFromFile(TESFile *apFile, DISTANT_3D_REF_DATA *apData);
    bool GetRefRespawns() const;
    void MarkAsPickedUp();
    void MarkAsDeleted();
    bool IsMarker() const;
    bool IsOcclusionMarker();
    const Hazard *IsHazard() const;
    Hazard *IsHazard();
    void MoveToStartingLocation();
    void GetStartingPosition(NiPoint3 &arOutLoc) const;
    BGSLocation *GetCurrentLocation() const;
    TESForm *GetSpace() const;
    bool GetInterior() const;
    TESWorldSpace *GetWorldSpace() const;
    TESObjectCELL *GetParentCell() const { return pParentCell; }
    void UpdateParentCell();
    void SetParentCellSimple(TESObjectCELL *apCell) { pParentCell = apCell; }
    void SetModelState(MODEL_STATE aeState) { eModelState = aeState; }
    MODEL_STATE QModelState() const { return static_cast<MODEL_STATE>(eModelState); }
    bool IsModelStateQueued() const { return eModelState == 1; }
    float GetDistanceFromPoint(const NiPoint3 &aPt) const;
    float GetDistanceSqFromPoint(const NiPoint3 &aPt) const;
    float GetDistanceFromReference(const TESObjectREFR *apRef, bool abDisabled, bool abSameSpace) const;
    float GetDistanceSqFromReference(const TESObjectREFR *apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    NiPoint3 GetDeltaForAngle(float afAngle);
    void FixAttachedBSObjectSizeAndTransform();
    static void BeginDeferredTransChangeCallback(BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> > &arDeferredCallbacksA);
    static void FinishDeferredTransChangeCallback();
    static void TransChangeCallback(bhkNPCollisionObjectBase *apCollision, unsigned int aiChanged);
    bool IsCrimeToActivate();
    void ShowWaterCurrentGeometry(bool abShow) const;
    void AttachSound(bool abAttach);
    bool ShouldPlaySound();
    void UpdateAddonNodeSounds(bool abDetachAll);
    void UpdateAddonNodeSoundsRecursive(NiAVObject *apRoot, bool abDetachAll);
    void PlayOneShotSoundAtRef(BGSSoundDescriptorForm &arSound);
    void ReleasePhantom();
    void CullChildMarkers(bool abCull);
    void AddWaterRefToWaterSystem();
    void RemoveWaterRefFromWaterSystem();
    float GetRelevantWaterHeight() const;
    void ResetRelevantWaterData() {
        if (pLoadedData) {
            pLoadedData->fRelevantWaterHeight = -FLT_MAX;
            pLoadedData->pCurrentWaterType = 0;
        }
    }
    void SetRelevantWaterHeight(float afHeight, bool abForce) {
        if (pLoadedData) {
            if (!abForce) {
                if (afHeight > pLoadedData->fRelevantWaterHeight)
                    pLoadedData->fRelevantWaterHeight = afHeight;
            } else {
                pLoadedData->fRelevantWaterHeight = afHeight;
            }
        }
    }
    TESWaterForm *GetRelevantWaterType() const { return pLoadedData ? pLoadedData->pCurrentWaterType : 0; }
    void SetRelevantWaterType(TESWaterForm *apWaterType) {
        if (pLoadedData)
            pLoadedData->pCurrentWaterType = apWaterType;
    }
    bool IsInWater() const { return GetRelevantWaterHeight() > data.Location.z; }
    bool QUnderwater();
    void SetUnderwater(bool abVal);
    void FindOverlappedCells(BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &arOutArray);
    bool UpdateMultiboundShapeTransformsRecursive(NiAVObject *apObject);
    LOADED_REF_DATA *GetLoadedData() const { return pLoadedData; }
    TBO_InstanceData *GetInstanceData() const { return spExtraList->GetInstanceData(); }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool QPredestroyed() const { return bPredestroyed; }
    void AttachEnchantmentVisuals(NiAVObject *ap3D, TESForm *apItemOverride, ExtraDataList *apExtra);
    bool QWantsDelete() const { return CheckInGameFormFlags(1); }
    void SetWantsDelete(bool abVal);
    bool QForcedPersistent() const { return CheckInGameFormFlags(2); }
    void SetForcedPersistent(bool abVal) { SetInGameFormFlags(2, abVal); }
    bool QHasAttachData() const { return CheckInGameFormFlags(4); }
    void SetHasAttachData(bool abVal) { SetInGameFormFlags(4, abVal); }
    bool QDragonCrashMarkerUsed() const { return CheckInGameFormFlags(16); }
    void SetDragonCrashMarkerUsed(bool);
    void AttachStaticAvoidNode(bool aAttach, float aRadius);
    bool IsSkyStaticRef() const;
    bool SetBoneCulled(const BSFixedString &arBoneNameC, bool abCull);
    const BGSInventoryList *QInventoryList() const { return pInventoryList; }
    template <class Functor>
    void QuickSortInventoryList(const Functor &arFunctor) { pInventoryList->QuickSort(arFunctor); }
protected:
    bool QRespawnFlag() const { return !CheckFormFlags(0x40000000); }
    void SetRespawnFlag(bool);
    void InitCollisionObject(NiNode *, bool, NiCollisionGroup *);
    void NotifyObstacleManagerOn3DChange(NiAVObject *ap3D);
    void UpdateDynamicNavmesh(const bool aIsActive);
    void AddMoveChangeFlag();
    OBJ_REFR *GetData() { return &data; }
    void CreateLoadedData();
    void FreeLoadedData();
private:
    void SpeakSoundHelper(const char *apSoundFile, BSSoundHandle &arSoundHand, BGSSoundOutput *apOutputType, TESTopic *apTopic);
    void CheckActorValueStorage(const ActorValueInfo &arInfo);
public:
    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID = REFR_ID;
protected:
    static __declspec(thread) TESObjectREFR *pBackgroundLoadingRef;
    static __declspec(thread) NiAVObject *pBackgroundLoading3D;
private:
    static TESObjectREFR *pPlayerRefr;
protected:
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA *pLoadedData;
    BGSInventoryList *pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

template <class T>
struct ForEachReferenceFunc {
private:
    ForEachReferenceFunc(const ForEachReferenceFunc<T> &arFunc);

public:
    ForEachReferenceFunc(const T &arFunc) : rFunc(arFunc) {}

    template <class Container>
    BSContainer::ForEachResult operator()(Container *apRefContainer) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (apRefContainer)
            eresult = operator()(*apRefContainer);
        return eresult;
    }

    template <class Container>
    BSContainer::ForEachResult operator()(Container &arRefContainer) const { return arRefContainer.ForEachReference(rFunc); }

private:
    ForEachReferenceFunc<T> &operator=(const ForEachReferenceFunc<T> &);
    const T &rFunc;
};
