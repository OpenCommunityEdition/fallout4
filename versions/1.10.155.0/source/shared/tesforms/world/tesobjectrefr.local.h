#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class AddAliasContainerListFunctor;
class AddCalcedObjectToInventoryFunctor;
class BGSEquipSlot;
class BGSInventoryItem;
class BGSInventoryList;
class BGSKeyword;
class BGSKeywordForm;
class BGSObjectInstance;
class BGSOutfit;
class BGSSoundDescriptorForm;
class BSFixedString;
class BipedAnim;
class CalcContainerWeight;
class CompletelyRemoveWornFunctor;
class ContainerItemExtra;
class ContainerObject;
class CopyToListFunctor;
class ExtraDataList;
class ExtraTextDisplayData;
class FindOutfitFunctor;
class FindTextDataFunctor;
class GetWornMaskVisitor;
class InitWornFunctor;
class InventoryScoringFunctor;
class NiAVObject;
class NiNode;
class NiTexture;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
class TESQuest;
class bhkNPCollisionObject;
struct BSTObjectArenaScrapAlloc;
struct CALCED_OBJECT;
struct INSTANCE_FILTER;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class NiTMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class TESObjectREFRFactory : public IFormFactory {
public:
    TESObjectREFRFactory();
    virtual ~TESObjectREFRFactory();
    virtual TESForm * Create();
    virtual const char * GetFormName() const;
    virtual ENUM_FORM_ID GetFormID() const;
};

}  // namespace `anonymous-namespace'

class FindTextDataFunctor {
    FindTextDataFunctor(const FindTextDataFunctor & arExtraRef);
public:
    FindTextDataFunctor(TESObjectREFR & arExtraRef);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
    ExtraTextDisplayData * QExtra() const;
private:
    FindTextDataFunctor & operator=(const FindTextDataFunctor &);
    TESObjectREFR & rExtraRef;  // 0x0
    ExtraTextDisplayData * pExtraTextDisplayData;  // 0x8
    BSContainer::ForEachResult eResult;  // 0x10
};

namespace `anonymous-namespace' {

struct BGSHavokSaveData {
    BGSHavokSaveData();
    BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32> TraversedCollisionObjectsA;  // 0x0
    const TESObjectREFR * pRef;  // 0x40
    NiAVObject * pObj3D;  // 0x48
    bhkNPCollisionObject * pCollisionRoot;  // 0x50
    void * pSaveLoadBuffer;  // 0x58
    unsigned int ActiveBodyCount;  // 0x60
    unsigned int InactiveBodyCount;  // 0x64
    unsigned int KeyframedBodyCount;  // 0x68
    unsigned int DismemberedBodyCount;  // 0x6c
    unsigned char Flags;  // 0x70
};

struct ColObjSaveLoad {
    ColObjSaveLoad(bhkNPCollisionObject &);
    ColObjSaveLoad();
    NiPoint3 LinVel;  // 0x0
    NiPoint3 AngVel;  // 0xc
    bhkNPCollisionObject * pColObj;  // 0x18
    bool ActiveBody;  // 0x20
    bool RestoreSetLocal;  // 0x21
    bool PrevSetLocal;  // 0x22
    bool ForceNoSync;  // 0x23
};

enum HAVOK_DATA_FLAGS {
    HAVOK_DATA_SAVED_VELOCITIES = 1,
    HAVOK_DATA_SKIPPED_ROOT_POSITION,
    HAVOK_DATA_SAVED_BONE_FLAGS = 4,
    HAVOK_DATA_SAVED_WEAPON_BONE = 8,
    HAVOK_DATA_PITCH_ROLL_SAVED = 16,
    HAVOK_DATA_CONTAINS_DISMEMBERED_BODIES = 32,
};

enum HAVOK_BONE_FLAGS {
    HAVOK_BONE_ACTIVE = 1,
    HAVOK_BONE_KEYFRAMED,
    HAVOK_BONE_SAVED_AV_TRANSF = 4,
    HAVOK_BONE_SYNC_ON_UPDATE = 8,
};

class ClearOriginalReferenceFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    ClearOriginalReferenceFunctor();
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
};

class BSTextureExtra : public NiExtraData {
public:
    BSTextureExtra(NiTexture *);
    virtual bool IsStreamable() const;
    virtual bool IsCloneable() const;
protected:
    NiPointer<NiTexture> spTexture;  // 0x18
};

class CurrentPlaneCollector {
public:
    CurrentPlaneCollector(NiAVObject *);
    void Run();
    BSVisit::BSVisitControl operator()(NiAVObject *);
protected:
    static BSFixedString cCurrentPlaneID;
public:
    BSScrapArray<NiAVObject *> PlanesA;  // 0x0
    NiPointer<NiAVObject> spRoot;  // 0x20
};

}  // namespace `anonymous-namespace'

class CullAddonsFunctor {
public:
    CullAddonsFunctor(bool abCull);
    BSVisit::BSVisitControl operator()(NiNode * apNode);
private:
    bool bCull;  // 0x0
};

namespace RefrAudioUtils {

class RefrLoopingSoundEntry : public BSIntrusiveRefCounted {
public:
    RefrLoopingSoundEntry(const BGSSoundDescriptorForm * apSound, float aMaxDistSq, bool aActive);
    const BGSSoundDescriptorForm * pSound;  // 0x8
    float MaxDistSq;  // 0x10
    bool Active;  // 0x14
};

}  // namespace RefrAudioUtils

namespace `anonymous-namespace' {

struct SAttach {
    static NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & QAttachMap();
};

}  // namespace `anonymous-namespace'

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
    RemoveOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR & arInventoryOwner);
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem & arTuple);
    virtual BSContainer::ForEachResult operator()(const BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> & arTuple);
};

class AddCalcedObjectToInventoryFunctor {
    AddCalcedObjectToInventoryFunctor(const AddCalcedObjectToInventoryFunctor &);
public:
    AddCalcedObjectToInventoryFunctor(TESObjectREFR & arRef, bool abSilent, TESForm * apLevItemSource);
    BSContainer::ForEachResult operator()(const CALCED_OBJECT & arObject);
private:
    AddCalcedObjectToInventoryFunctor & operator=(const AddCalcedObjectToInventoryFunctor &);
    TESObjectREFR & rRef;  // 0x0
    TESForm * pLevItemSource;  // 0x8
    bool bSilent;  // 0x10
};

class FindOutfitFunctor {
    FindOutfitFunctor(const FindOutfitFunctor &);
public:
    FindOutfitFunctor(const BGSOutfit & arOutfit, TESBoundObject * apTargetObj);
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    bool QFound() const;
private:
    FindOutfitFunctor & operator=(const FindOutfitFunctor &);
    const BGSOutfit & rOutfit;  // 0x0
    TESBoundObject * pTargetObj;  // 0x8
    bool bFound;  // 0x10
};

class FindEquippedObjectFunctor {
public:
    FindEquippedObjectFunctor(TESBoundObject * apObject, BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    const BGSObjectInstance & QObject() const;
private:
    TESBoundObject * pObject;  // 0x0
    BIPED_OBJECT eBodyPart;  // 0x8
    ENUM_FORM_ID eFormType;  // 0xc
    BGSObjectInstance Object;  // 0x10
};

class CompletelyRemoveWornFunctor {
    CompletelyRemoveWornFunctor(const CompletelyRemoveWornFunctor & arRef);
public:
    CompletelyRemoveWornFunctor(TESObjectREFR & arRef);
    void operator()(TESBoundObject * apPreviouslyWornObject, const BGSEquipSlot * apEquipSlot);
private:
    CompletelyRemoveWornFunctor & operator=(const CompletelyRemoveWornFunctor &);
    TESObjectREFR & rRef;  // 0x0
};

class GetWornMaskVisitor {
    GetWornMaskVisitor(const GetWornMaskVisitor &);
public:
    GetWornMaskVisitor();
    unsigned int QMask() const;
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    GetWornMaskVisitor & operator=(const GetWornMaskVisitor &);
    unsigned int uiMask;  // 0x0
};

class InitWornFunctor {
    InitWornFunctor(const InitWornFunctor &);
public:
    InitWornFunctor(TESObjectREFR & arRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & arspBipedAnim, ENUM_FORM_ID aeFormType);
    InitWornFunctor(TESObjectREFR & arRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & arspBipedAnim);
    bool ItemQualifies(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arItem);
    bool GetShouldAttemptVisitFavorite(TESBoundObject * apObj) const;
private:
    InitWornFunctor & operator=(const InitWornFunctor &);
    TESObjectREFR & rRef;  // 0x0
    const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & rspBipedAnim;  // 0x8
    ENUM_FORM_ID eTargetFormType;  // 0x10
    ENUM_FORM_ID eCurrentFormType;  // 0x14
    TESBoundObject * pCurrentObj;  // 0x18
    bool bFavorites;  // 0x20
    bool bOK;  // 0x21
};

class CopyToListFunctor {
    CopyToListFunctor(const CopyToListFunctor & arTargetCopy);
public:
    CopyToListFunctor(BGSInventoryList & arTargetCopy);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    CopyToListFunctor & operator=(const CopyToListFunctor &);
public:
    bool bWornItems;  // 0x0
private:
    BGSInventoryList & rTargetCopy;  // 0x8
};

class CollectUsedUniqueIDsVisitor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
    unsigned short FindUnusedID() const;
private:
    BSTHashMap<unsigned short, bool, BSTDefaultScatterTable> UsedIDMap;  // 0x0
};

class AddWornItemFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
    AddWornItemFunctor(unsigned int, TESObjectREFR &);
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    virtual BSContainer::ForEachResult operator()(const BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> &);
};

class FindEquippedObjFunctor {
public:
    FindEquippedObjFunctor(TESBoundObject * apObj);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arItem);
    bool QFound() const;
    unsigned int QFoundStack() const;
    static unsigned int NoStack();
private:
    TESBoundObject * pObj;  // 0x0
    unsigned int uiFoundStack;  // 0x8
    unsigned int uiCurrentStack;  // 0xc
};

class FindFormIDFunctor {
public:
    FindFormIDFunctor(unsigned int auiID, bool abSkipRefHandleCheck);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
    bool QFound() const;
private:
    unsigned int uiSearchForID;  // 0x0
    bool bSkipRefHandleCheck;  // 0x4
    bool bFound;  // 0x5
};

class CountInventoryFunctor {
public:
    CountInventoryFunctor(bool abOnlyCountPlayable, bool abOnlyCountEquipped);
    bool IsPlayable(TESBoundObject * apObj, const TBO_InstanceData * apData);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arItem);
    unsigned int QCount() const;
private:
    TESBoundObject * pObject;  // 0x0
    unsigned int uiCount;  // 0x8
    bool bOnlyCountPlayable;  // 0xc
    bool bOnlyCountEquipped;  // 0xd
};

class CalcContainerWeight : public BGSInventoryList::InventoryWeightFunctor {
    CalcContainerWeight(const CalcContainerWeight & arRef);
public:
    CalcContainerWeight(TESObjectREFR & arRef);
    virtual float CalcItemWeight(const BGSInventoryItem & arItem);
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem & arStack);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arStack);
private:
    CalcContainerWeight & operator=(const CalcContainerWeight &);
    TESObjectREFR & rRef;  // 0x10
    TESBoundObject * pCurrObj;  // 0x18
    float fItemWeight;  // 0x20
};

class HasQuestObjectFunctor {
public:
    HasQuestObjectFunctor();
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    bool QFound() const;
private:
    bool bFound;  // 0x0
};

class HasAliasedObjectFunctor {
public:
    HasAliasedObjectFunctor();
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    bool QFound() const;
private:
    bool bFound;  // 0x0
};

class AddAliasContainerListFunctor {
    AddAliasContainerListFunctor(const AddAliasContainerListFunctor &);
public:
    AddAliasContainerListFunctor(TESObjectREFR & arRef, TESQuest * apQuest, unsigned int auiAliasID);
    void AddAliasContainerObject(TESBoundObject * apObject, int aiCount, ContainerItemExtra * apItemExtra, TESQuest * apQuest, unsigned int auiAliasID, const INSTANCE_FILTER * apInstanceFilter);
    BSContainer::ForEachResult operator()(ContainerObject * apContainerObj);
private:
    AddAliasContainerListFunctor & operator=(const AddAliasContainerListFunctor &);
    TESObjectREFR & rRef;  // 0x0
    TESQuest * pQuest;  // 0x8
    unsigned int uiAliasID;  // 0x10
};

class InventoryScoringFunctor {
public:
    virtual BSContainer::ForEachResult EvaluateObject(const BGSInventoryItem & arItem, const BGSObjectInstance & arObject);
    virtual bool ItemQualifies(const BGSObjectInstance &) const = 0;
protected:
    InventoryScoringFunctor(const InventoryScoringFunctor & apUser);
public:
    InventoryScoringFunctor(const TESForm * apUser);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BGSObjectInstance QBestCandidate() const;
    unsigned int QBestCandidateCount() const;
    float QBestScore() const;
protected:
    InventoryScoringFunctor & operator=(const InventoryScoringFunctor &);
    const TESForm * pUser;  // 0x8
    BGSObjectInstance BestCandidate;  // 0x10
    unsigned int uiBestCandidateCount;  // 0x20
    float fBestScore;  // 0x24
};

class GetBestWeaponFunctor : public InventoryScoringFunctor {
public:
    GetBestWeaponFunctor(const TESForm * apUser, COMBAT_WEAPON_TYPE aeCWType, WEAPON_TYPE aeWType, bool abUseCannotWear);
    virtual BSContainer::ForEachResult EvaluateObject(const BGSInventoryItem & arItem, const BGSObjectInstance & arObject);
    virtual bool ItemQualifies(const BGSObjectInstance & arObject) const;
private:
    COMBAT_WEAPON_TYPE eCombatWeaponType;  // 0x28
    WEAPON_TYPE eWeaponType;  // 0x2c
    BIPED_OBJECT eBipedObject;  // 0x30
};

class GetBestAmmoFunctor : public InventoryScoringFunctor {
public:
    GetBestAmmoFunctor(const TESForm * apUser);
    virtual bool ItemQualifies(const BGSObjectInstance & arObject) const;
};

class GetBestArmorFunctor : public InventoryScoringFunctor {
public:
    GetBestArmorFunctor(const TESForm * apUser, BIPED_OBJECT aeBipedObject, bool abUseCannotWear);
    virtual BSContainer::ForEachResult EvaluateObject(const BGSInventoryItem & arItem, const BGSObjectInstance & arObject);
    virtual bool ItemQualifies(const BGSObjectInstance & arObject) const;
private:
    BIPED_OBJECT eBipedObject;  // 0x28
    bool bUseCannotWear;  // 0x2c
};

class GetBestLightFunctor : public InventoryScoringFunctor {
public:
    GetBestLightFunctor(const TESForm * apUser);
    virtual bool ItemQualifies(const BGSObjectInstance & arObject) const;
};

namespace `anonymous-namespace' {

class GetKeywordItemCountFunctor {
public:
    GetKeywordItemCountFunctor(const BGSKeyword *, ENUM_FORM_ID, bool, BSScrapArray<TESForm *> *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    unsigned int QCount() const;
private:
    BSScrapArray<TESForm *> * pOutObjectsA;  // 0x0
    const BGSKeywordForm * pBaseKeywords;  // 0x8
    const BGSKeyword * pKeyword;  // 0x10
    TESForm * pCurrObject;  // 0x18
    unsigned int uiCount;  // 0x20
    ENUM_FORM_ID eFormType;  // 0x24
    bool bEquippedOnly;  // 0x28
};

}  // namespace `anonymous-namespace'
