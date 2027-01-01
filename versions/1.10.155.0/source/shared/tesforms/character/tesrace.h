#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/iomanagerdef.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsattackdataform.h"
#include "shared/formcomponents/bgsbehaviorgraphmodel.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/bgsskinform.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/bgstexturemodel.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/formcomponents/testexture.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"

class ActorValueInfo;
class BGSArtObject;
class BGSBodyPart;
class BGSBodyPartData;
class BGSColorForm;
class BGSDebris;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSExplosion;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSVoiceType;
class BSTArrayHeapAllocator;
class GameSettingCollection;
class IKeywordFormBase;
class NiAVObject;
class QueuedFile;
class TBO_InstanceData;
class TESFile;
class TESModelTri;
class TESNPC;
class TESObjectWEAP;
class TESQuest;
class TESRace;
struct EquipSlotData;
struct IDLE_CHATTER_VALUE;
struct RACE_DATA;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class BSScrapArray;
template <class T> class SettingT;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BGSCharacterMorph { class FacialBoneRegion; struct BONE_MODIFIER_MIN_MAX; struct BoneBaseScales; struct Group; struct Preset; struct Slider; struct Transform; }
namespace BGSCharacterTint { namespace Template { class Entry; class Group; class Groups; }}
namespace BSStreamer { class ScrapStreamer; }
namespace InteractionUtils { struct InteractionCombatData; }
namespace Movement { struct TypeData; }

struct IDLE_CHATTER_VALUE {
    IDLE_CHATTER_VALUE();
    float fMin;  // 0x0
    float fMax;  // 0x4
};

struct RACE_DATA {
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    float fHeight[2];  // 0x0
    NiPoint3 kWeight[2];  // 0x8
    int iFlags;  // 0x20
    float fAccelerate;  // 0x24
    float fDecelerate;  // 0x28
    RACE_SIZE eRaceSize;  // 0x2c
    BIPED_OBJECT eHeadObject;  // 0x30
    BIPED_OBJECT eHairObject;  // 0x34
    BIPED_OBJECT eBeardObject;  // 0x38
    float fInjuredHealthPercent;  // 0x3c
    BIPED_OBJECT eShieldObject;  // 0x40
    BIPED_OBJECT eBodyObject;  // 0x44
    float fAimAngleTolerance;  // 0x48
    float fFlightRadius;  // 0x4c
    float fAngleAccelerate;  // 0x50
    float fAngleTolerance;  // 0x54
    unsigned int uiFlags2;  // 0x58
    NiPoint3 MountOffset;  // 0x5c
    NiPoint3 DismountOffset;  // 0x68
    NiPoint3 MountCameraOffset;  // 0x74
    BIPED_OBJECT ePipboyObject;  // 0x80
    short sXPValue;  // 0x84
    BGSExplosion * pOnCrippleExplosion;  // 0x88
    BGSDebris * pOnCrippleGenericDebris;  // 0x90
    BGSImpactDataSet * pOnCrippleImpactDataSet;  // 0x98
    float fOnCrippleGenericDebrisScale;  // 0xa0
    unsigned char cOnCrippleGenericDebrisCount;  // 0xa4
    unsigned char cOnCrippleDecalCount;  // 0xa5
    BGSExplosion * pDismemberExplosion;  // 0xa8
    BGSDebris * pDismemberGenericDebris;  // 0xb0
    BGSImpactDataSet * pDismemberImpactDataSet;  // 0xb8
    float fDismemberGenericDebrisScale;  // 0xc0
    unsigned char cDismemberGenericDebrisCount;  // 0xc4
    unsigned char cDismemberDecalCount;  // 0xc5
    BGSExplosion * pExplosion;  // 0xc8
    BGSDebris * pExplosionGenericDebris;  // 0xd0
    BGSImpactDataSet * pExplosionImpactDataSet;  // 0xd8
    float fExplosionGenericDebrisScale;  // 0xe0
    unsigned char cExplosionGenericDebrisCount;  // 0xe4
    unsigned char cExplosionDecalCount;  // 0xe5
    BGSExplosion * pSubsegmentExplosion;  // 0xe8
    float fMaxPitch;  // 0xf0
    float fMaxRoll;  // 0xf4
    float fDefaultHeadHeight;  // 0xf8
};

struct EquipSlotData {
    EquipSlotData(BGSEquipSlot * apEquipSlot, const BSFixedString & arEquipSlotNode);
    bool operator==(const BGSEquipSlot * apEquipSlot) const;
    bool operator==(const EquipSlotData & apEquipSlot) const;
    BGSEquipSlot * pEquipSlot;  // 0x0
    BSFixedString EquipSlotNode;  // 0x8
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList, public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    struct MOVEMENT_SPEED_OVERRIDE {
        MOVEMENT_SPEED_OVERRIDE();
        const TESRace::MOVEMENT_SPEED_OVERRIDE & operator=(const TESRace::MOVEMENT_SPEED_OVERRIDE &);
        bool operator==(const TESRace::MOVEMENT_SPEED_OVERRIDE &) const;
        BGSMovementType * pMoveType;  // 0x0
        Movement::MaxSpeeds OverrideData;  // 0x8
    };
    struct FaceRelatedData {
        FaceRelatedData();
        ~FaceRelatedData();
        void InitItem(TESForm * apOwnerForm, SEX aeSex);
        void ValidateData(TESForm * apOwnerForm, SEX aeSex);
        bool GetHasData();
        BGSCharacterTint::Template::Groups * pTintingTemplate;  // 0x0
        BSTArray<BGSTextureSet *, BSTArrayHeapAllocator> * pFaceDetailsTextureSetsA;  // 0x8
        BGSTextureSet * pDefaultFaceDetailsTextureSet;  // 0x10
        BSTArray<TESNPC *, BSTArrayHeapAllocator> * pPresetNPCsA;  // 0x18
        BSTArray<BGSColorForm *, BSTArrayHeapAllocator> * pAvailableHairColorsA;  // 0x20
        BGSColorForm * pDefaultHairColor;  // 0x28
        BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> * pHeadPartsA;  // 0x30
        BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator> * pMorphGroupsA;  // 0x38
        BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> * pFacialBoneRegionsA;  // 0x40
        BGSCharacterMorph::FacialBoneRegion * pNeckFatFacialBoneRegion;  // 0x48
        NiPoint3 kNeckFatAdjustmentScales;  // 0x50
        BSFixedString WrinkleMapPath;  // 0x60
    };
    struct BodyMorphData {
        ~BodyMorphData();
        BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable> BoneBaseScales;  // 0x0
        BSTHashMap<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable> BoneModifiers;  // 0x30
    };
    typedef BSScrapArray<BGSHeadPart *> ScrapHeadPartArray;
    TESRace();
    virtual ~TESRace();
    unsigned int GetModelLength(SEX aeSex) const;
    const char * GetModel(SEX aeSex, bool abChargen) const;
    const TESModel * GetTESModel(SEX aeSex, bool abChargen) const;
    TESModel * GetTESModel(SEX aeSex, bool abChargen);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable> * GetBoneBaseScales(SEX aeSex) const;
    const BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable> * GetBoneBaseScalesC(SEX) const;
    const NiPoint3 & GetWeight(SEX aeSex) const;
    RACE_DATA * GetData();
    float GetHeight(SEX aeSex) const;
    float GetDefaultHeadHeight() const;
    int GetRaceFlags() const;
    virtual bool GetPlayable(const TBO_InstanceData *) const;
    bool GetFaceGenHead() const;
    bool GetChildRace() const;
    BGSVoiceType * GetDefaultVoiceType(SEX aeSex) const;
    bool GetNotPushable() const;
    bool GetNoRotatingToHeadtrack() const;
    bool GetTiltFrontBack() const;
    bool GetTiltLeftRight() const;
    bool DoesSwim() const;
    bool FightsInWater() const;
    bool GoesOverWater() const;
    bool DoesWalk() const;
    bool DoesFly() const;
    bool IsImmobile() const;
    bool GetNoBloodSpray() const;
    bool GetNoBloodDecal() const;
    bool GetNoWeaponBlood() const;
    bool QOverlayHeadPartList() const;
    bool QOverrideHeadPartList() const;
    bool QUsesHeadTrackAnims() const;
    bool QFootIKUseWorldRaycasts() const;
    bool QCollideWithRagdoll() const;
    bool QRegenHPDuringCombat() const;
    bool QAlwaysUseProxyController() const;
    bool QCanPickupItems() const;
    bool QAllowMultipleShaderEffects() const;
    bool QCanDualWield() const;
    bool AvoidsRoads() const;
    bool QNonHostile() const;
    bool QMountSupportsDirectControl() const;
    bool QAllowMountCombat() const;
    RACE_HEAD_AXIS QHeadAxis() const;
    bool DoesFloat() const;
    bool QCanMeleeWhenKnockedDown() const;
    bool QUseIdleChatterDuringCombat() const;
    bool QIsUngendered() const;
    void SetUngendered(bool);
    bool QCanMoveWhenKnockedDown() const;
    bool QUsesLargeActorPathing() const;
    bool QUseSubsegmentDamage() const;
    bool QDeferKillInFlight() const;
    bool QCalcCCRotationCenter() const;
    bool QAllowProceduralCrashLand() const;
    bool QDisableWeaponCulling() const;
    bool QUseOptimalSpeeds() const;
    bool QHasFacialRig() const;
    void SetHasFacialRig(bool);
    bool QCanUseCrippledLimbs() const;
    bool QQuadController() const;
    bool QUseLowPriorityPushable() const;
    bool QCannotUsePlayableItems() const;
    float QAccelerateRate() const;
    float QDecelerateRate() const;
    float QAngleAccelerateRate() const;
    float QAngleTolerance() const;
    bool QUseVelocityObstacles() const;
    float QInjuredHealthPercent() const;
    RACE_SIZE QRaceSize() const;
    BIPED_OBJECT QHeadObject() const;
    BIPED_OBJECT QHairObject() const;
    BIPED_OBJECT QBeardObject() const;
    BIPED_OBJECT QShieldObject() const;
    BIPED_OBJECT QPipboyObject() const;
    BIPED_OBJECT QBodyObject() const;
    float QAimAngleTolerance() const;
    void SetAimAngleTolerance(float);
    float QFlightRadius() const;
    void SetFlightRadius(float);
    const NiPoint3 & QMountOffset() const;
    void SetMountOffset(const NiPoint3 &);
    const NiPoint3 & QDismountOffset() const;
    void SetDismountOffset(const NiPoint3 &);
    const NiPoint3 & QMountCameraOffset() const;
    void SetMountCameraOffset(const NiPoint3 &);
    void SetHeadAxis(unsigned int);
    BGSAttachParentArray & QAttachParents();
    float QMaxPitch() const;
    void SetMaxPitch(float);
    float QMaxRoll() const;
    void SetMaxRoll(float);
    BGSBodyPartData * GetBodyPartData() const;
    void SetBodyPartData(BGSBodyPartData * apData);
    virtual BGSSoundTagComponent * GetSoundTagComponent();
    BGSSoundDescriptorForm * GetSoundForTag(const BSFixedString & arTag) const;
    bool GetMovementTypeDataForMovementType(const BGSMovementType * apMoveType, Movement::TypeData & arRetTypeData) const;
    bool GetMaxSpeedsForMovementType(const BGSMovementType * apMoveType, Movement::MaxSpeeds & arRetMaxSpeeds) const;
    BGSMovementType * GetBaseMovementType(BGSMovementType::BaseMoveType aeMoveType) const;
    bool QSpellAlignedWithNode() const;
    void SetDefaultVoiceType(SEX aeSex, BGSVoiceType * apVoiceType);
    bool UseBipedObjectFor1stPerson(BIPED_OBJECT aeBipedObject);
    float GetClampFaceGeoValue();
    float GetClampFaceGeoValue2();
    void SetClampFaceGeoValue(float);
    void SetClampFaceGeoValue2(float);
    TESModel * GetHeadPartModel(SEX aeSex, unsigned int auiIndex);
    BGSTextureSet * GetHeadPartTextureSet(SEX aeSex, unsigned int auiIndex) const;
    const TESModelTri * GetRaceMorph(SEX aeSex, unsigned int auiIndex) const;
    unsigned int QNumHeadParts(SEX) const;
    BGSHeadPart * QDefaultHeadPart(SEX, unsigned int) const;
    BGSHeadPart * GetDefaultHeadPart(SEX aeSex, BGSHeadPart::HeadPartType aeType) const;
    bool AddDefaultHeadPart(SEX aeSex, BGSHeadPart * apHeadPart);
    bool AddDefaultHeadPartSimple(SEX aeSex, BGSHeadPart * apPart);
    void SetDefaultHeadPart(SEX aeSex, unsigned int auiIndex, BGSHeadPart * apHeadPart);
    void RemoveDefaultHeadPart(SEX aeSex, BGSHeadPart * apPart);
    bool GetHasDefaultHeadPart(SEX aeSex, BGSHeadPart * apPart);
    BSTArray<BGSColorForm *, BSTArrayHeapAllocator> * QAvailableHairColors(SEX aeSex) const;
    void AddAvailableHairColor(SEX aeSex, BGSColorForm * apColor);
    BSTArray<TESNPC *, BSTArrayHeapAllocator> * QAvailableHeadPresets(SEX aeSex) const;
    void AddPresetNPC(SEX aeSex, TESNPC * apNPC);
    BGSColorForm * QDefaultHairColor(SEX aeSex);
    void SetDefaultHairColor(SEX aeSex, BGSColorForm * apCol);
    BGSTextureSet * QDefaultFaceDetailsTextureSet(SEX aeSex);
    unsigned int QFaceDetailsTextureSetIndex(SEX, BGSTextureSet *);
    void SetDefaultFaceDetailsTextureSet(SEX aeSex, BGSTextureSet * apSet);
    static int GetHairColor(char aiIndex);
    static const char * GetHairColorName(char aiIndex);
    const char * QHairColorLookupTexture() const;
    const char * QHairColorLookupTextureExt() const;
    bool IsHeadPartInArray(BGSHeadPart *, SEX) const;
    TESModel * GetBodyTextureModel(SEX);
    void SetBodyTextureModel(SEX aeSex, const char * apFilename);
    const char * QBehaviorGraph(SEX aeSex) const;
    const BSFixedString & QBehaviorGraphProjectName(SEX) const;
    const BSFixedString & QRootBehaviorGraphName(SEX aeSex) const;
    void InitializeRootBehaviorGraphNames();
    void StripFacegenTextures(NiAVObject * apObj);
    bool GetBodyTextureFileName(TESNPC *, BIPED_OBJECT, char *);
    BGSMaterialType * GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetBloodImpactMaterial(BGSMaterialType *);
    BGSArtObject * GetDismemberBloodArt(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetDismemberBloodArt(BGSArtObject *);
    const BGSTextureSet * GetMeatCapTextureSet(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetMeatCapTextureSet(BGSTextureSet * apTextureSet);
    const BGSTextureSet * GetMeatCollarTextureSet(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetMeatCollarTextureSet(BGSTextureSet * apTextureSet);
    BGSExplosion * GetOnCrippleExplosion(BGSBodyPart * apBodyPart) const;
    const BGSDebris * GetOnCrippleGenericDebris(BGSBodyPart * apBodyPart) const;
    unsigned char GetOnCrippleGenericDebrisCount(BGSBodyPart * apBodyPart) const;
    float GetOnCrippleGenericDebrisScale(BGSBodyPart * apBodyPart) const;
    BGSImpactDataSet * GetOnCrippleImpactDataSet(BGSBodyPart * apBodyPart) const;
    unsigned char GetOnCrippleDecalCount(BGSBodyPart * apBodyPart) const;
    BGSExplosion * GetDismemberExplosion(BGSBodyPart * apBodyPart) const;
    const BGSDebris * GetDismemberGenericDebris(BGSBodyPart * apBodyPart) const;
    unsigned char GetDismemberGenericDebrisCount(BGSBodyPart * apBodyPart) const;
    float GetDismemberGenericDebrisScale(BGSBodyPart * apBodyPart) const;
    BGSImpactDataSet * GetDismemberImpactDataSet(BGSBodyPart * apBodyPart) const;
    unsigned char GetDismemberDecalCount(BGSBodyPart * apBodyPart) const;
    BGSExplosion * GetExplosion(BGSBodyPart * apBodyPart) const;
    const BGSDebris * GetExplosionGenericDebris(BGSBodyPart * apBodyPart) const;
    unsigned char GetExplosionGenericDebrisCount(BGSBodyPart * apBodyPart) const;
    float GetExplosionGenericDebrisScale(BGSBodyPart * apBodyPart) const;
    BGSImpactDataSet * GetExplosionImpactDataSet(BGSBodyPart * apBodyPart) const;
    unsigned char GetExplosionDecalCount(BGSBodyPart * apBodyPart) const;
    BGSExplosion * GetSubsegmentExplosion() const;
    void SetExplosion(BGSExplosion *);
    void SetExplosionGenericDebris(BGSDebris *);
    void SetExplosionImpactDataSet(BGSImpactDataSet *);
    void SetDismemberExplosion(BGSExplosion *);
    void SetDismemberGenericDebris(BGSDebris *);
    void SetDismemberImpactDataSet(BGSImpactDataSet *);
    void SetOnCrippleExplosion(BGSExplosion *);
    void SetOnCrippleGenericDebris(BGSDebris *);
    void SetOnCrippleImpactDataSet(BGSImpactDataSet *);
    void SetSubsegmentExplosion(BGSExplosion *);
    BGSSoundDescriptorForm * QCorpseOpenSound();
    void SetCorpseOpenSound(BGSSoundDescriptorForm * apOpenSound);
    BGSSoundDescriptorForm * QCorpseCloseSound();
    void SetCorpseCloseSound(BGSSoundDescriptorForm * apCloseSound);
    const BSTArray<EquipSlotData, BSTArrayHeapAllocator> & QEquipSlotArray() const;
    bool QCanUseEquipSlot(BGSEquipSlot *) const;
    void AddEquipSlot(BGSEquipSlot * apEquipSlot);
    void RemoveEquipSlot(BGSEquipSlot * apEquipSlot);
    const BGSEquipSlot * GetEquipSlot(BGSEquipIndex aEquipIndex) const;
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot * apEquipSlot) const;
    unsigned int GetEquipIndexCount() const;
    const BSFixedString & GetEquipSlotNode(BGSEquipIndex aEquipIndex) const;
    void SetUnarmedWeapon(TESObjectWEAP * apWeapon);
    TESObjectWEAP * QUnarmedWeapon() const;
    bool QCanUseWeaponType(WEAPON_TYPE aeType) const;
    bool QCanUseWeapons() const;
    bool QCanUseMeleeWeapons() const;
    void SetCanUseEquipType(unsigned int auiEquipType, bool abValue);
    bool QCanUseEquipType(unsigned int auiEquipType) const;
    static float GetSexFaceOffset(SEX aeSex);
    unsigned int GetPhonemeTargetCount() const;
    const BSFixedString & GetPhonemeString(unsigned int) const;
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> & GetPhonemeNames() const;
    bool QNoKnockedDowns() const;
    bool QCantOpenDoors() const;
    bool QAllowPCDialogue() const;
    bool QAllowPickPocket() const;
    void SetXPValue(short);
    short QXPValue() const;
    BGSCharacterTint::Template::Entry * AddTintEntry(BGSCharacterTint::Template::Group *, BGSCharacterTint::EntrySlot, const char *);
    BGSCharacterTint::Template::Group * AddTintGroup(SEX aeSex, const char * apName);
    BGSCharacterTint::Template::Groups * GetTintingTemplate(SEX aeSex);
    BGSCharacterTint::Template::Entry * GetTintingTemplateEntryByID(unsigned short ausID) const;
    void GetApplicableMorphSliders(SEX aeSex, BSScrapArray<unsigned int> & arArrayToFill) const;
    BGSCharacterMorph::Slider & CreateMorphSlider(unsigned int auiSpecifyID);
    void RemoveMorphGroup(BGSCharacterMorph::Group & arGroup);
    void RemoveMorphSlider(BGSCharacterMorph::Slider &);
    BGSCharacterMorph::Slider * GetMorphSlider(unsigned int auiID) const;
    BGSCharacterMorph::Group * GetMorphGroup(SEX aeSex, unsigned int auiIndex) const;
    BGSCharacterMorph::Group * GetMorphGroup(SEX aeSex, const BSFixedString & arcName, bool abCreateIfNotExist);
    BGSCharacterMorph::FacialBoneRegion * CreateFacialBoneRegion(SEX aeSex, unsigned int auiID);
    BGSCharacterMorph::FacialBoneRegion * GetFacialBoneRegion(SEX aeSex, const char * apName) const;
    BGSCharacterMorph::FacialBoneRegion * GetFacialBoneRegion(unsigned int auiID) const;
    SEX GetFacialBoneRegionSex(unsigned int auiID) const;
    BGSCharacterMorph::FacialBoneRegion * GetFacialBoneRegionByIndex(SEX aeSex, unsigned int auiIndex) const;
    unsigned int QFacialBoneRegionCount(SEX aeSex) const;
    bool RemoveFacialBoneRegion(unsigned int auiID);
    bool CalcFacialBoneTransform(BGSCharacterMorph::Transform & arResult, const BSFixedString & arcBone, unsigned int auiRegionID, const BGSCharacterMorph::Transform & arWeights, float aIntensity) const;
    unsigned int GetMorphGroupCount(SEX) const;
    const BGSCharacterMorph::Group * GetOwnerMorphGroupForPreset(SEX aeSex, unsigned int aPresetID) const;
    const BGSCharacterMorph::Group * GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const;
    const BGSCharacterMorph::Group * GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const;
    unsigned int GetMorphGroupIndex(SEX aeSex, const BGSCharacterMorph::Group & arGroup) const;
    bool ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound);
    void GetBodyMorphBoneModifierFilename(SEX aeSex, char * apBuffer, unsigned __int64 auiBufferSize) const;
    bool ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound);
    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const;
    bool ReadFacialBoneRegions(SEX aeSex);
    void GetFacialBoneRegionsFilename(SEX aeSex, char * apBuffer, unsigned __int64 auiBufferSize) const;
    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX * GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString & arBoneName) const;
    BGSCharacterMorph::Preset * GetMorphPreset(unsigned int auiID) const;
    NiPoint3 QNeckFatAdjustmentScales(SEX aeSex) const;
    void SetNeckFatAdjustmentScales(SEX aeSex, const NiPoint3 & arkScales);
    const BGSCharacterMorph::FacialBoneRegion * GetNeckFatFacialBoneRegion(SEX aeSex) const;
    void SetWrinkleMapPath(SEX aSex, const char * apPath);
    const char * GetWrinkleMapPath(SEX aSex) const;
    float GetChatterMinValue() const;
    float GetChatterMaxValue() const;
    void SetChatterMinValue(float afMin);
    void SetChatterMaxValue(float afMax);
    const BSFixedString & GetBipedObjectNameFixedString(BIPED_OBJECT aiIndex) const;
    const char * GetBipedObjectName(BIPED_OBJECT aiIndex) const;
    unsigned int GetBipedObjectCount();
    static const BSFixedString & QUnnamedBipedObjectString();
    const ActorValueInfo * QBipedObjectCondition(BIPED_OBJECT aiIndex) const;
    BGSTextureSet * GetFaceDetailsTextureSet(SEX aeSex, unsigned int auiIndex) const;
    BSTArray<BGSTextureSet *, BSTArrayHeapAllocator> * QFaceDetailsTextureSets(SEX aeSex) const;
    void SetFaceDetailsTextureSet(SEX aeSex, unsigned int auiIndex, BGSTextureSet * apTextureSet);
    void AddFaceDetailsTextureSet(SEX aeSex, BGSTextureSet * apTextureSet);
    bool GetIsVampire() const;
    const char * GetRaceMorphName() const;
    TESRace * QArmorParentRace() const;
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
    void GetAttackAnimationArray(SEX aeSex, const IKeywordFormBase * apActor, const BSScrapArray<const IKeywordFormBase *> & arEquipmentArray, BSScrapArray<InteractionUtils::InteractionCombatData> & arAttackAnimationArray) const;
    float CalculateMeleeAttackTime(const TESObjectWEAP * apWeapon) const;
    static void ValidateRaceAnimationData();
    void ValidateAnimationData() const;
    void ValidateAttackData() const;
    static void ValidateRaceStanceData();
    void ValidateStanceData() const;
    TESQuest * QDialogueQuest() const;
    void SetDialogueQuest(TESQuest *);
private:
    bool GetMovementTypeSpeedOverrides(const BGSMovementType * apMoveType, Movement::MaxSpeeds & arOutSpeeds) const;
    void SetMovementTypeSpeedOverrides(BGSMovementType * apMoveType, const Movement::MaxSpeeds * apSpeeds);
    TESRace::FaceRelatedData * QFaceRelatedData(SEX);
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
protected:
    static SettingT<GameSettingCollection> sRaceBodyTextureModelMale;
    static SettingT<GameSettingCollection> sRaceBodyTextureModelFemale;
    static SettingT<GameSettingCollection> fRaceGeneticVariation;
public:
    static const unsigned int uiTypeID;
private:
    static BSFixedString strUnknownBipedObjectName;
    static BSTHashMap<const TESRace *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable> AllIdleChatterMinMaxMap;
protected:
    TESModel pSkeletonModel[2];  // 0xc0
    TESModel pSkeletonChargenModel[2];  // 0x120
    RACE_DATA Data;  // 0x180
    float fClampFaceGeoValue;  // 0x280
    float fClampFaceGeoValue2;  // 0x284
    BGSTextureModel pBodyTextureModels[2];  // 0x288
    BGSBehaviorGraphModel pBehaviorGraph[2];  // 0x2e8
    BSFixedString pRootBehaviorGraphName[2];  // 0x348
    BSFixedString pBehaviorGraphProjectName[2];  // 0x358
    BGSVoiceType * pDefaultVoiceType[2];  // 0x368
    BGSBodyPartData * pBodyPartData;  // 0x378
    BGSSoundTagComponent SoundTagComponent;  // 0x380
    BGSAttachParentArray AttachParents;  // 0x388
private:
    BSFixedString cFormEditorID;  // 0x3a0
    BGSMaterialType * pBloodImpactMaterial;  // 0x3a8
    BGSArtObject * pDismemberBlood;  // 0x3b0
    BGSTextureSet * pMeatCapTextureSet;  // 0x3b8
    BGSTextureSet * pMeatCollarTextureSet;  // 0x3c0
    BGSSoundDescriptorForm * pCorpseOpenSound;  // 0x3c8
    BGSSoundDescriptorForm * pCorpseCloseSound;  // 0x3d0
    BSFixedString cBipedObjectNameA[32];  // 0x3d8
    ActorValueInfo * pBipedObjectConditionA[32];  // 0x4d8
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> EquipSlotArray;  // 0x5d8
    unsigned int uiValidEquipTypes;  // 0x5f0
    TESObjectWEAP * pUnarmedWeapon;  // 0x5f8
    TESRace * pMorphRace;  // 0x600
    TESRace * pArmorParentRace;  // 0x608
    TESQuest * pDialogueQuest;  // 0x610
    BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator> SpeedOverrideA;  // 0x618
    BSTArray<BSFixedString, BSTArrayHeapAllocator> pPhonemeTargetsA;  // 0x630
    BSTHashMap<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable> MorphSliders;  // 0x648
    BGSMovementType * pBaseMoveTypesA[4];  // 0x678
    TESRace::FaceRelatedData * pFaceRelatedData[2];  // 0x698
    TESRace::BodyMorphData * pBodyMorphData[2];  // 0x6a8
    TESTexture HairColorLookupTexture;  // 0x6b8
    TESTexture HairColorLookupTextureExt;  // 0x6c8
};
