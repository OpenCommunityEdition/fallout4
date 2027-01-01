#pragma once
#include "shared/misc/xgamesetting.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgsoverridepackcollection.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobject.h"

class Actor;
class ActorValueInfo;
class BGSAssociationType;
class BGSColorForm;
class BGSHeadPart;
class BGSKeyword;
class BGSKeywordForm;
class BGSListForm;
class BGSLoadFormBuffer;
class BGSMaterialSwap;
class BGSObjectInstance;
class BGSOutfit;
class BGSRelationship;
class BGSSaveFormBuffer;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSVoiceType;
class BSFaceGenNiNode;
class BSFixedString;
class BSTArrayHeapAllocator;
class BSTriShape;
class BipedAnim;
class CreatureSounds;
class EnchantmentItem;
class GameSettingCollection;
class MenuOpenCloseEvent;
class NiAVObject;
class NiColorA;
class NiNode;
class TESBoundObject;
class TESClass;
class TESCombatStyle;
class TESFaction;
class TESFile;
class TESForm;
class TESFurniture;
class TESNPC;
class TESObjectARMO;
class TESObjectREFR;
class TESPackage;
class TESRace;
struct NPC_DATA;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> class SettingT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSCharacterMorph { struct Preset; struct Transform; }
namespace BGSCharacterTint { class Entries; class Entry; }
namespace BGSCharacterTint { namespace Template { class Groups; }}
namespace BSSkin { class Instance; }
namespace BSStreamer { class BGSFormStreamer; }
namespace TESNPCHelper { struct MergeHeadPartsFunctor; struct RemoveHeadPartsFunctor; }

enum LINEAR_WEIGHT_VALUE {
    LWV_THIN,
    LWV_MUSCULAR = 50,
    LWV_FAT = 100,
};

namespace HeadPart {

struct HideHeadPartFunctor {
    HideHeadPartFunctor(NiNode *apNode, unsigned int auiObjectNumber, bool abHide)
        : pNode(apNode), uiObjectNumber(auiObjectNumber), bHide(abHide) {}
    BSContainer::ForEachResult operator()(BGSHeadPart *apPart) const;
    NiNode *pNode;
    unsigned int uiObjectNumber;
    bool bHide;
};

}  // namespace HeadPart

struct NPC_DATA {
    NPC_DATA() : sAutoCalcHealth(0), sAutoCalcActionPoints(0), usFarDistance(0), cGearedUpWeapons(1) {}
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    unsigned short usFarDistance;
    unsigned char cGearedUpWeapons;
};

class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection, public BGSForcedLocRefType, public BGSNativeTerminalForm, public BSTEventSink<MenuOpenCloseEvent> {
public:
    class InstanceData : public TBO_InstanceData {
        InstanceData();
    public:
        InstanceData(const TESNPC &arNPC) :
            pForcedInventory(0),
            pEnchantments(0),
            pMaterialSwapA(0),
            pKeywords(0),
            fColorRemappingIndex(FLT_MAX),
            sXPOffset(arNPC.actorData.sXPValueOffset) {
        }
        virtual ~InstanceData() {
            delete pForcedInventory;
            delete pEnchantments;
            delete pMaterialSwapA;
            delete pKeywords;
            pKeywords = 0;
        }
        const TESNPC::InstanceData &operator=(const TESNPC::InstanceData &arData) {
            if (arData.pForcedInventory && arData.pForcedInventory->QSize() > 0) {
                if (!pForcedInventory)
                    pForcedInventory = new BSTArray<TESBoundObject *, BSTArrayHeapAllocator>;
                arData.pForcedInventory->CopyTo(*pForcedInventory);
            } else {
                delete pForcedInventory;
                pForcedInventory = 0;
            }
            if (arData.pEnchantments && arData.pEnchantments->QSize() > 0) {
                if (!pEnchantments)
                    pEnchantments = new BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>;
                arData.pEnchantments->CopyTo(*pEnchantments);
            } else {
                delete pEnchantments;
                pEnchantments = 0;
            }
            if (arData.pMaterialSwapA && arData.pMaterialSwapA->QSize() > 0) {
                if (!pMaterialSwapA)
                    pMaterialSwapA = new BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>;
                arData.pMaterialSwapA->CopyTo(*pMaterialSwapA);
            } else {
                delete pMaterialSwapA;
                pMaterialSwapA = 0;
            }
            if (arData.pKeywords && !arData.pKeywords->IsEmpty()) {
                if (!pKeywords)
                    pKeywords = new BGSKeywordForm;
                pKeywords->CopyComponent(arData.pKeywords);
            } else {
                DeleteKeywordData();
            }
            sXPOffset = arData.sXPOffset;
            return *this;
        }
        virtual void PostAttach3D(NiAVObject *ap3D, TESObjectREFR *apRef) const;
        virtual BGSKeywordForm *GetKeywordData() const;
        virtual void CreateKeywordData();
        virtual void DeleteKeywordData();
        virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *GetEnchantmentArray() const;
        virtual void CreateEnchantmentArray();
        virtual void DeleteEnchantmentArray();
        virtual BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *GetMaterialSwapArray() const;
        virtual void CreateMaterialSwapArray();
        virtual void DeleteMaterialSwapArray();
        virtual float GetColorRemappingIndex() const;
        BSTArray<TESBoundObject *, BSTArrayHeapAllocator> *pForcedInventory;
        BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *pEnchantments;
        BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *pMaterialSwapA;
        BGSKeywordForm *pKeywords;
        float fColorRemappingIndex;
        short sXPOffset;
    };
    struct MorphPreset {
        const char *pPrefix;
        SettingT<GameSettingCollection> *pCountSetting;
    };
    struct HeadRelatedData {
        HeadRelatedData(const TESNPC::HeadRelatedData &arThat);
        HeadRelatedData();
        ~HeadRelatedData();
        TESNPC::HeadRelatedData &operator=(const TESNPC::HeadRelatedData &arThat);
        bool operator==(const TESNPC::HeadRelatedData &arOther) const;
        BGSColorForm *pHairColor;
        BGSColorForm *pFacialHairColor;
        BGSTextureSet *pFaceDetails;
    };
    typedef BSScrapArray<BGSHeadPart *> ScrapHeadPartArray;
    TESNPC();
    virtual ~TESNPC();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void Copy(TESForm *apCopy);
    void CopyHeadData(const TESNPC *apNPC, bool abSetFaceNPC);
    void ScaleFaceBones(BSSkin::Instance *apSkin) const;
    void ScaleFaceBones(NiAVObject *apRoot, bool aUpdate3D) const;
    void FillBoneScaleMap(NiAVObject *apRoot, BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *&arpMap, const NiPoint3 *apWeight) const;
    static void ScaleSkinBones(BSSkin::Instance *ahRequester, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *apRoot, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *apBoneScaleMap, const NiPoint3 *aFirstPerson);
    void ScaleSkinBones(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRequester, NiAVObject *apRoot, const NiPoint3 *apWeight) const;
    void ScaleSkinBones(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRequester, NiAVObject *apRoot, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *apBoneScaleMap, bool aFirstPerson) const;
    static void ScaleSkinBone(NiAVObject *apRoot, const char *apBoneName, NiPoint3 &arkScale);
    virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *apCopyFrom) const;
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
    virtual BGSSoundDescriptorForm *GetSoundForTag(const BSFixedString &arTag) const;
    const char *GetModel(bool abChargen) const;
    void GetBehaviorGraphName(BSFixedString &aOutFileName) const;
    static bool GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex, BSFixedString &arOutFileName, bool abFirst);
    bool GetRootBehaviorGraphName(BSFixedString &arOutFileName) const;
    static void GetChargenModelName(char *apBuffer, unsigned int auiBufferLength, const char *apModelName, bool abFemale);
    const BSTArray<TESBoundObject *, BSTArrayHeapAllocator> *GetForcedInventory(const TESNPC::InstanceData *apData) const {
        if (apData)
            return apData->pForcedInventory;
        return 0;
    }
    short GetXPValue(const TESNPC::InstanceData *apData) const;
    TESRace *GetRace() const { return GetFormRace(); }
    void SetRace(TESRace *apRace);
    BGSListForm *QGiftFilter() const { return pGiftFilter; }
    TESFaction *QCrimeFaction() const { return pCrimeFaction; }
    void SetCrimeFaction(TESFaction *apFaction) { pCrimeFaction = apFaction; }
    virtual bool SwitchRace(TESRace *apRace);
    void CopyMorphAndHeadDataFromNPC(const TESNPC *apSource);
    void SetFaceNPC(TESNPC *apNPC) { pFaceNPC = apNPC; }
    TESNPC *QFaceNPC() const { return pFaceNPC; }
    const TESNPC *GetRootFaceNPC() const;
    TESNPC *GetRootFaceNPC();
    TESPackage *ComputeDefaultPackage(Actor *apActor) { return ComputePackage(apActor, GetDefaultPackList()); }
    TESPackage *ComputeSpectatorOverrideInteruptPackage(Actor *apActor);
    TESPackage *ComputeCorpseOverrideInteruptPackage(Actor *apActor);
    TESPackage *ComputeGuardWarnOverrideInteruptPackage(Actor *apActor);
    TESPackage *ComputeEnterCombatOverrideInteruptPackage(Actor *apActor);
    TESPackage *ComputeFollowerCommandPackage(Actor *apActor);
    TESPackage *ComputePlayerOnElevatorOverridePackage(Actor *apActor);
    void AddRelationship(BGSRelationship *apRel);
    void RemoveRelationship(BGSRelationship *apRel);
    bool HasAssociationType(BGSAssociationType *apType) const;
    bool HasFamilyRelationship() const;
    const BGSRelationship *GetBestRelationship() const;
    const BGSRelationship *GetWorstRelationship() const;
    void MakeFriendIntoEnemyofPlayer();
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    static void StoreUniqueActor(Actor *apActor);
    static void ClearUniqueActor(Actor *apActor);
    static Actor *GetUniqueActor(TESNPC *apNPC);
    const char *GetShortName() const;
    bool AddMorphPreset(unsigned int auiPresetID, float afValue);
    BGSCharacterMorph::Preset *GetMorphPreset(const BSFixedString &arcGroupName, bool abUseDefaultIfNone) const;
    void ResetMorphSliderValues();
    float GetMorphSliderValue(unsigned int auiSliderID) const;
    void SetMorphSliderValue(unsigned int auiSliderID, float afValue);
    const char *GetMorphNameForSlider(unsigned int auiSliderID, float afVal) const;
    void GetFacialBoneRegionTransform(unsigned int auiRegionID, BGSCharacterMorph::Transform &arTransform) const;
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform &arTransform);
    void CalcFacialBoneTransform(BGSCharacterMorph::Transform &arTransform, const BSFixedString &arcBone) const;
    bool GetHasFacialBoneRegionData() const;
    void SetFacialBoneMorphIntensity(float aIntensity);
    float GetFacialBoneMorphIntensity() const;
    void ResetFacialBoneValues();
    const BSTHashMap<unsigned int, BGSCharacterMorph::Transform, BSTDefaultScatterTable> *QFacialBoneRegionSliderValues() const;
    TESFurniture *QPowerArmorFurniture() const { return pPowerArmorFurn; }
    BGSOutfit *QDefaultOutfit() const { return pDefOutfit; }
    void SetDefaultOutfit(BGSOutfit *apOutfit);
    BGSOutfit *QSleepOutfit() const { return pSleepOutfit; }
    void SetSleepOutfit(BGSOutfit *apOutfit);
    float QFarDistance() const { return static_cast<float>(data.usFarDistance); }
    void SetFarDistance(float);
    unsigned char QGearedUpWeapons() const { return data.cGearedUpWeapons; }
    void SetGearedUpWeapons(unsigned char);
    BGSListForm *GetDefaultPackList() const;
    TESClass *GetClass() const { return pCl; }
    void SetClass(TESClass *apClass);
    TESObjectARMO *GetSkin() const;
    TESObjectARMO *GetFarSkin() const { return pFarSkin; }
    NPC_DATA *GetData() { return &data; }
    bool QDoesntBleed() const { return actorData.iActorBaseFlags & 0x10000; }
    void SetDoesntBleed(bool);
    bool QUseOppositeGenderAnimations() const { return (actorData.iActorBaseFlags & 0x80000) ? true : false; }
    void SetUseOppositeGenderAnimations(bool abVal) { SetFlagBit(0x80000, abVal, true); }
    bool QDiffuseAlphaTest() const { return actorData.iActorBaseFlags & 0x1000000; }
    void SetDiffuseAlphaTest(bool);
    static float GetSexFaceOffset(SEX);
    float GetSexFaceOffset();
    BGSHeadPart *GetHeadPart(BGSHeadPart::HeadPartType aeType);
    BGSHeadPart *GetHeadPart(BGSHeadPart::HeadPartType aeType) const;
    BGSColorForm *QHairColor() const { return pHeadRelatedData ? pHeadRelatedData->pHairColor : 0; }
    const BGSColorForm *GetHairColor() const;
    void SetHairColor(BGSColorForm *apCol);
    BGSColorForm *QFacialHairColor() const { return pHeadRelatedData ? pHeadRelatedData->pFacialHairColor : 0; }
    const BGSColorForm *GetFacialHairColor() const;
    void SetFacialHairColor(BGSColorForm *apCol);
    BGSTextureSet *QFaceDetails() const { return pHeadRelatedData ? pHeadRelatedData->pFaceDetails : 0; }
    void SetFaceDetails(BGSTextureSet *apFaceDetails);
    bool AddHeadPart(BGSHeadPart *apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts);
    void RemoveHeadPart(BGSHeadPart *apHeadPart, bool abRemoveExtraParts);
    bool CanUseHeadPart(BGSHeadPart *apPart) const;
    bool GetFaceCustomizationTextureFileName(char *apFileName, unsigned int aiSize, unsigned int auiTexType);
    void CalculateBodyTintColor(NiColorA &arResult, BGSCharacterTint::Entry *apSkinToneTintingEntry, bool abForceCalculate, bool abAllowCheckout);
    BGSTextureSet *GetBodyTextureSet() const;
    void ApplyWeightFaceMorph(BSTriShape *) const;
    void ApplyWeightFaceMorph(BSFaceGenNiNode *) const;
    void ApplyAllCustomizationMorphs(BGSHeadPart *arHeadPartA, BSFaceGenNiNode *apHeadNode) const;
    void ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart *> &arHeadPartA, BSFaceGenNiNode *apHeadNode) const;
    virtual bool Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aicount);
    bool GetActivateOverrideText(BGSLocalizedString &arOutString) const;
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *, bool, TESObjectREFR *, float) const;
    static void ClearStaticData();
    virtual void InitItemImpl();
    void UpdateAttachPointsFromRace(TESRace *apOldRace);
    virtual void CopyFromTemplateForms(TESActorBase **appForceTemplateA);
    virtual void Clone3D(TESObjectREFR *apRef, NiPointer<NiAVObject> &arsp3d);
    virtual void UnClone3D(TESObjectREFR *apRequester);
    void InitValues(bool abPC);
    void InitParts(TESObjectREFR *apRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBipedAnim, bool abForceInitDefaultWorn);
    bool GetFaceGenGeomFileName(char *apFileName) const;
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart *> &arScrapHeadPartA) const;
    void GetHeadNodes(NiPointer<BSFaceGenNiNode> &) const;
    void InitNaked(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBipedAnim);
    bool InitWornObject(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBipedAnim, const BGSObjectInstance &arObject);
    void ReplaceRefModel(TESObjectREFR *apRef);
    bool IsHeadPartInArray(BGSHeadPart *apPart) const {
        BGSHeadPart **pworkingHeadPartsA = pHeadPartsA;
        unsigned int uiworkingNumHeadParts = uiNumHeadParts;
        if (QUsingAlternateHeadPartList()) {
            pworkingHeadPartsA = GetAlternateHeadPartList(this);
            uiworkingNumHeadParts = GetAlternateHeadPartListSize(this);
        }
        bool bresult = false;
        for (unsigned int i = 0; i < uiworkingNumHeadParts && !bresult; ++i)
            bresult = pworkingHeadPartsA[i] == apPart;
        return bresult;
    }
    void ClearHeadParts(BGSHeadPart **&apHeadPartsA, unsigned int &auiNumHeadParts);
    void ClearHeadParts();
    void CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart *> &arHeadParts);
    void CopyHeadPartsFrom(BGSHeadPart *const *apHeadParts, unsigned int auiNumHeadParts);
    void CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart *> &arHeadParts, BGSHeadPart **&apToHeadPartsA, unsigned int &auiToNumHeadParts);
    void CopyHeadPartsFrom(BGSHeadPart *const *apFromHeadPartsA, unsigned int auiFromNumHeadParts, BGSHeadPart **&apToHeadPartsA, unsigned int &auiToNumHeadParts);
    unsigned int QHeadPartArraySize() const { return uiNumHeadParts; }
    void AddUniqueHeadType(BGSHeadPart *apHeadPart);
    void RemoveHeadType(BGSHeadPart::HeadPartType aeType);
    virtual TESCombatStyle *GetCombatStyle();
    SOUND_LEVEL QSoundLevel() const { return static_cast<SOUND_LEVEL>(ucSoundLevel); }
    int GetSoundLevelValue();
    void SetSoundLevel(SOUND_LEVEL aeValue) { ucSoundLevel = aeValue; }
    const CreatureSounds *GetEffectiveCreatureSounds() const;
    void RemoveInvalidHeadParts(bool abWarn, bool abReplaceWithDefaults, bool abAddRemoveExtraParts);
    void ReplaceInvalidFacePresets(bool abWarn);
    void RemoveInvalidSliderValues(bool abWarn);
    static void FillCharGenPresetList(TESRace *apRace, SEX aeSex, BSScrapArray<TESNPC *> &arOutList);
    float GetRaceHeight(const TESRace *apOverrideRace) const;
    float GetHeight(const TESObjectREFR &arRef, const TESRace *apOverrideRace) const;
    void SetHeight(float);
    void SetHeightMax(float);
    const NiPoint3 &GetWeight(const TESObjectREFR &arRef, NiPoint3 &arkWeight) const;
    const NiPoint3 &QMorphWeight() const { return MorphWeight; }
    void SetMorphWeight(const NiPoint3 &arkWeight);
    static void ConvertFloatToMorphWeight(float afWeight, NiPoint3 &arkWeight);
    static const NiPoint3 &QDefaultMorphWeight();
    virtual void SetObjectVoiceType(BGSVoiceType *apType) { pVoiceType = apType; }
    virtual BGSVoiceType *GetObjectVoiceType() const;
    void AutoCalcSkillsAttributes();
    int ModAutoCalcActorValue(const ActorValueInfo &arInfo, int aiAmount, bool &abCapped);
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
    virtual void SetActorValue(const ActorValueInfo &arInfo, float afValue);
    virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const;
    void LoadSharedPlayerData(const BSStreamer::BGSFormStreamer &arStreamer);
    virtual bool FindInFileFast(TESFile *apFile);
    unsigned int GetFileOffset();
    void ApplyChangesToTemplatedNPCs() const;
    TESPackage *ComputePackage(Actor *apActor, BGSListForm *apFormList);
    const BGSCharacterTint::Entries *QTintingData() const { return pTintingData; }
    void FreeTintingData(bool abOnlyIfUnused);
    void SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor);
    const BGSCharacterTint::Template::Groups *GetTintingTemplate() const;
    const BSTHashMap<unsigned int, float, BSTDefaultScatterTable> *QFaceMorphSliders() const;
    void CopyMorphSlidersTo(BSTHashMap<unsigned int, float, BSTDefaultScatterTable> &arCopyTo) const {
        arCopyTo.Clear(false);
        if (pMorphSliderValues)
            pMorphSliderValues->CopyTo(arCopyTo);
    }
    void CopyMorphSlidersFrom(const BSTHashMap<unsigned int, float, BSTDefaultScatterTable> &arCopyFrom);
    static void InitMorphRegionDefinitions();
    float GetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION arcBoneName) const;
    float GetBodyMorphRegionValue(const BSFixedString &arcBoneName) const;
    void SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue);
    static void FreeDefaultNPC();
    bool QUsingAlternateHeadPartList() const;
    static BGSHeadPart **GetAlternateHeadPartList(const TESNPC *apNPC);
    static unsigned int GetAlternateHeadPartListSize(const TESNPC *apNPC);
    static void SetAlternateHeadPartList(const TESNPC *apNPC, BGSHeadPart **apList, unsigned int auiCount);
    TESRace *QOriginalRace() { return pOriginalRace; }
    static void ClearThreadLocalStorage();
    BGSAttachParentArray &QAttachParents() { return AttachParents; }
    void BakeChargenMorphs(NiNode *apDestFaceNode, NiNode *apSrcFaceNode, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *apBoneScaleMap);
protected:
    virtual void SetCombatStyle(TESCombatStyle *apCombatStyle);
    static TESNPC *GetDefaultNPC();
    short QAutoCalcHealth() const { return data.sAutoCalcHealth; }
    void SetAutoCalcHealth(short asHealth) { data.sAutoCalcHealth = asHealth; }
    short QAutoCalcActionPoints() const { return data.sAutoCalcActionPoints; }
    void SetAutoCalcActionPoints(short asActionPoints) { data.sAutoCalcActionPoints = asActionPoints; }
    bool IsHeadRelatedDataRequired() const;
    void IntegrityCheckForPackFormLists(BGSListForm *&arpFormList, const char *apListName);
private:
    void MorphFaceBone(NiAVObject *apObj, bool aUpdate3D) const;
    bool ValidHead() const;
    void ExportFaceTexture();
    void ExportFaceGeometry(BSFaceGenNiNode *, BSFaceGenNiNode *, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *);
    TESNPC *QSoundCreature() const { return ((actorData.iActorBaseFlags & 0x100) ? true : false) ? 0 : pSoundCreature; }
    void SetSoundCreature(TESNPC *apCreature);
    CreatureSounds *QCreatureSounds() const { return ((actorData.iActorBaseFlags & 0x100) ? true : false) ? pCreatureSounds : 0; }
    CreatureSounds *GetOrCreateCreatureSounds();
public:
    template <class Functor>
    void ForEachHeadPart(const Functor &t) const {
        BGSHeadPart **pworkingHeadPartsA = pHeadPartsA;
        unsigned int uiworkingNumHeadParts = uiNumHeadParts;
        if (QUsingAlternateHeadPartList()) {
            pworkingHeadPartsA = GetAlternateHeadPartList(this);
            uiworkingNumHeadParts = GetAlternateHeadPartListSize(this);
        }
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < uiworkingNumHeadParts && eresult == BSContainer::Continue; ++i)
            eresult = t(pworkingHeadPartsA[i]);
    }
public:
    static const unsigned int uiTypeID = NPC__ID;
protected:
    static SettingT<GameSettingCollection> fNPCGeneticVariation;
    static BSSimpleList<TESNPC *> CharGenPresetFaceList;
    static BSTHashMap<const TESNPC *, BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AlternateHeadPartListMap;
private:
    static TESNPC *pDefaultNPC;
protected:
    BGSAttachParentArray AttachParents;
    NPC_DATA data;
    TESClass *pCl;
    TESNPC::HeadRelatedData *pHeadRelatedData;
    BGSListForm *pGiftFilter;
    TESCombatStyle *pCombatStyle;
    unsigned int iFileOffset;
    TESRace *pOriginalRace;
    TESNPC *pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
private:
    union {
        TESNPC *pSoundCreature;
        CreatureSounds *pCreatureSounds;
    };
    BGSLocalizedString ShortName;
    TESObjectARMO *pFarSkin;
    TESFurniture *pPowerArmorFurn;
    BGSOutfit *pDefOutfit;
    BGSOutfit *pSleepOutfit;
    BGSListForm *pDefaultPackList;
    TESFaction *pCrimeFaction;
    BGSHeadPart **pHeadPartsA;
    BSTArray<float, BSTArrayHeapAllocator> *pMorphRegionSliderValuesA;
    BSTHashMap<unsigned int, BGSCharacterMorph::Transform, BSTDefaultScatterTable> *pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
    unsigned char ucSoundLevel;
    unsigned char uiBodyTintColorR;
    unsigned char uiBodyTintColorG;
    unsigned char uiBodyTintColorB;
    unsigned char uiBodyTintColorA;
    BSTArray<BGSRelationship *, BSTArrayHeapAllocator> *pRelationshipA;
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable> *pMorphSliderValues;
    BGSCharacterTint::Entries *pTintingData;
};

namespace TESNPCHelper {

struct MergeHeadPartsFunctor {
    MergeHeadPartsFunctor(BSScrapArray<BGSHeadPart *> &arHeadPartA, unsigned int &auiUsedFlags) :
        pHeadPartA(&arHeadPartA),
        puiUsedFlags(&auiUsedFlags) {
    }
    BSContainer::ForEachResult operator()(BGSHeadPart *apPart) const {
        if (apPart) {
            bool bused = (*puiUsedFlags & (1 << apPart->QType())) != 0;
            bool ballowed = !BGSHeadPart::GetMustHeadPartBeUnique(apPart->QType());
            if (!bused || ballowed) {
                AddUnique(*pHeadPartA, apPart);
                *puiUsedFlags |= 1 << apPart->QType();
                apPart->ForEachExtraHeadPart(TESNPCHelper::MergeHeadPartsFunctor(*pHeadPartA, *puiUsedFlags));
            }
        }
        return BSContainer::Continue;
    }
private:
    TESNPCHelper::MergeHeadPartsFunctor &operator=(const TESNPCHelper::MergeHeadPartsFunctor &);
    BSScrapArray<BGSHeadPart *> *pHeadPartA;
    unsigned int *puiUsedFlags;
};

struct RemoveHeadPartsFunctor {
    RemoveHeadPartsFunctor(BSScrapArray<BGSHeadPart *> &);
    BSContainer::ForEachResult operator()(BGSHeadPart *) const;
private:
    TESNPCHelper::RemoveHeadPartsFunctor &operator=(const TESNPCHelper::RemoveHeadPartsFunctor &);
    BSScrapArray<BGSHeadPart *> &rHeadPartA;
};

}  // namespace TESNPCHelper
