#pragma once
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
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
#ifdef BETAVERSION
#include "bscore/bstobjectarena.h"
class BSFixedString;
struct BSTObjectArenaScrapAlloc;
#endif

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
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class BSScrapArray;
template <class T> class SettingT;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BGSCharacterMorph { class FacialBoneRegion; struct BONE_MODIFIER_MIN_MAX; struct BoneBaseScales; struct Group; struct Preset;
        struct Slider; struct Transform; }
namespace BGSCharacterTint { namespace Template { class Entry; class Group; class Groups; }}
namespace BSStreamer { class ScrapStreamer; }
namespace InteractionUtils { struct InteractionCombatData; }
namespace Movement { struct TypeData; }

struct IDLE_CHATTER_VALUE {
    IDLE_CHATTER_VALUE() : fMin(0.0f), fMax(0.0f) {}
    float fMin;
    float fMax;
};

struct RACE_DATA {
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    float fHeight[2];
    NiPoint3 kWeight[2];
    int iFlags;
    float fAccelerate;
    float fDecelerate;
    RACE_SIZE eRaceSize;
    BIPED_OBJECT eHeadObject;
    BIPED_OBJECT eHairObject;
    BIPED_OBJECT eBeardObject;
    float fInjuredHealthPercent;
    BIPED_OBJECT eShieldObject;
    BIPED_OBJECT eBodyObject;
    float fAimAngleTolerance;
    float fFlightRadius;
    float fAngleAccelerate;
    float fAngleTolerance;
    unsigned int uiFlags2;
    NiPoint3 MountOffset;
    NiPoint3 DismountOffset;
    NiPoint3 MountCameraOffset;
    BIPED_OBJECT ePipboyObject;
    short sXPValue;
    BGSExplosion *pOnCrippleExplosion;
    BGSDebris *pOnCrippleGenericDebris;
    BGSImpactDataSet *pOnCrippleImpactDataSet;
    float fOnCrippleGenericDebrisScale;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cOnCrippleDecalCount;
    BGSExplosion *pDismemberExplosion;
    BGSDebris *pDismemberGenericDebris;
    BGSImpactDataSet *pDismemberImpactDataSet;
    float fDismemberGenericDebrisScale;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    BGSExplosion *pExplosion;
    BGSDebris *pExplosionGenericDebris;
    BGSImpactDataSet *pExplosionImpactDataSet;
    float fExplosionGenericDebrisScale;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cExplosionDecalCount;
    BGSExplosion *pSubsegmentExplosion;
    float fMaxPitch;
    float fMaxRoll;
    float fDefaultHeadHeight;
};

struct EquipSlotData {
    EquipSlotData(BGSEquipSlot *apEquipSlot, const BSFixedString &arEquipSlotNode = BSFixedString::QEmptyString())
        : pEquipSlot(apEquipSlot), EquipSlotNode(arEquipSlotNode) {}
    bool operator==(const BGSEquipSlot *apEquipSlot) const { return pEquipSlot == apEquipSlot; }
    bool operator==(const EquipSlotData &apEquipSlot) const;
    BGSEquipSlot *pEquipSlot;
    BSFixedString EquipSlotNode;
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList, public BGSSkinForm,
        public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    struct MOVEMENT_SPEED_OVERRIDE {
        MOVEMENT_SPEED_OVERRIDE() : pMoveType(0), OverrideData() { memset(&OverrideData, 0, sizeof(OverrideData)); }
        const TESRace::MOVEMENT_SPEED_OVERRIDE &operator=(const TESRace::MOVEMENT_SPEED_OVERRIDE &);
        bool operator==(const TESRace::MOVEMENT_SPEED_OVERRIDE &) const;
        BGSMovementType *pMoveType;
        Movement::MaxSpeeds OverrideData;
    };
    struct FaceRelatedData {
        FaceRelatedData()
            : pTintingTemplate(0), pFaceDetailsTextureSetsA(0), pDefaultFaceDetailsTextureSet(0), pPresetNPCsA(0),
              pAvailableHairColorsA(0), pDefaultHairColor(0), pHeadPartsA(0), pMorphGroupsA(0), pFacialBoneRegionsA(0),
              pNeckFatFacialBoneRegion(0), kNeckFatAdjustmentScales(NiPoint3::ZERO) {}
        ~FaceRelatedData();
        void InitItem(TESForm *apOwnerForm, SEX aeSex);
        void ValidateData(TESForm *apOwnerForm, SEX aeSex);
        bool GetHasData();
        BGSCharacterTint::Template::Groups *pTintingTemplate;
        BSTArray<BGSTextureSet *> *pFaceDetailsTextureSetsA;
        BGSTextureSet *pDefaultFaceDetailsTextureSet;
        BSTArray<TESNPC *> *pPresetNPCsA;
        BSTArray<BGSColorForm *> *pAvailableHairColorsA;
        BGSColorForm *pDefaultHairColor;
        BSTArray<BGSHeadPart *> *pHeadPartsA;
        BSTArray<BGSCharacterMorph::Group *> *pMorphGroupsA;
        BSTArray<BGSCharacterMorph::FacialBoneRegion *> *pFacialBoneRegionsA;
        BGSCharacterMorph::FacialBoneRegion *pNeckFatFacialBoneRegion;
        NiPoint3 kNeckFatAdjustmentScales;
        BSFixedString WrinkleMapPath;
    };
    struct BodyMorphData {
        ~BodyMorphData();
        BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *> BoneBaseScales;
        BSTHashMap<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *> BoneModifiers;
    };
    typedef BSScrapArray<BGSHeadPart *> ScrapHeadPartArray;
    TESRace();
    virtual ~TESRace();
    unsigned int GetModelLength(SEX aeSex) const;
    const char *GetModel(SEX aeSex, bool abChargen) const;
    const TESModel *GetTESModel(SEX aeSex, bool abChargen) const {
        const TESModel *pretmodel = abChargen ? &pSkeletonChargenModel[aeSex] : &pSkeletonModel[aeSex];
        return pretmodel->GetModelLength() == 0 ? &pSkeletonModel[SEX_MALE] : pretmodel;
    }
    TESModel *GetTESModel(SEX aeSex, bool abChargen) {
        TESModel *pretmodel = abChargen ? &pSkeletonChargenModel[aeSex] : &pSkeletonModel[aeSex];
        return pretmodel->GetModelLength() == 0 ? &pSkeletonModel[SEX_MALE] : pretmodel;
    }
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *> *GetBoneBaseScales(SEX aeSex) const;
    const BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *> *GetBoneBaseScalesC(SEX) const;
    const NiPoint3 &GetWeight(SEX aeSex) const;
    RACE_DATA *GetData();
    float GetHeight(SEX aeSex) const {
        if (static_cast<unsigned int>(aeSex) <= 1)
            return Data.fHeight[aeSex];
        return 0.0f;
    }
    float GetDefaultHeadHeight() const { return Data.fDefaultHeadHeight; }
    int GetRaceFlags() const;
    virtual bool GetPlayable(const TBO_InstanceData *) const { return Data.iFlags & 1; }
    bool GetFaceGenHead() const { return (Data.iFlags & 0x2) != 0; }
    bool GetChildRace() const { return (Data.iFlags & 0x4) != 0; }
    BGSVoiceType *GetDefaultVoiceType(SEX aeSex) const { return pDefaultVoiceType[aeSex]; }
    bool GetNotPushable() const { return (Data.iFlags & 0x400) != 0; }
    bool GetNoRotatingToHeadtrack() const { return (Data.iFlags & 0x1000) != 0; }
    bool GetTiltFrontBack() const { return (Data.iFlags & 0x8) != 0; }
    bool GetTiltLeftRight() const { return (Data.iFlags & 0x10) != 0; }
    bool DoesSwim() const { return (Data.iFlags & 0x40) != 0; }
    bool FightsInWater() const { return !DoesSwim() ? false : ((Data.iFlags & 0x800) ? false : true); }
    bool GoesOverWater() const { return ((Data.iFlags & 0x80) ? true : false) || ((Data.uiFlags2 & 0x4) ? true : false); }
    bool DoesWalk() const { return (Data.iFlags & 0x100) != 0; }
    bool DoesFly() const { return (Data.iFlags & 0x80) != 0; }
    bool IsImmobile() const { return (Data.iFlags & 0x200) != 0; }
    bool GetNoBloodSpray() const { return (Data.iFlags & 0x2000) != 0; }
    bool GetNoBloodDecal() const { return (Data.iFlags & 0x4000) != 0; }
    bool GetNoWeaponBlood() const { return (Data.iFlags & 0x2000000) != 0; }
    bool QOverlayHeadPartList() const { return (Data.iFlags & 0x4000000) != 0; }
    bool QOverrideHeadPartList() const { return (Data.iFlags & 0x8000000) != 0; }
    bool QUsesHeadTrackAnims() const { return (Data.iFlags & 0x8000) != 0; }
    bool QFootIKUseWorldRaycasts() const { return (Data.iFlags & 0x20000) != 0; }
    bool QCollideWithRagdoll() const { return (Data.iFlags & 0x40000) != 0; }
    bool QRegenHPDuringCombat() const { return (Data.iFlags & 0x80000) != 0; }
    bool QAlwaysUseProxyController() const { return (Data.iFlags & 0x1000000) != 0; }
    bool QCanPickupItems() const { return (Data.iFlags & 0x10000000) != 0; }
    bool QAllowMultipleShaderEffects() const { return (Data.iFlags & 0x20000000) != 0; }
    bool QCanDualWield() const;
    bool AvoidsRoads() const { return (Data.iFlags & static_cast<int>(0x80000000)) != 0; }
    bool QNonHostile() const { return (Data.uiFlags2 >> 1) & 1; }
    bool QMountSupportsDirectControl() const { return (Data.uiFlags2 >> 3) & 1; }
    bool QAllowMountCombat() const { return (Data.uiFlags2 >> 4) & 1; }
    RACE_HEAD_AXIS QHeadAxis() const { return static_cast<RACE_HEAD_AXIS>((Data.uiFlags2 >> 5) & 3); }
    bool DoesFloat() const { return (Data.uiFlags2 >> 2) & 1; }
    bool QCanMeleeWhenKnockedDown() const { return (Data.uiFlags2 >> 7) & 1; }
    bool QUseIdleChatterDuringCombat() const { return (Data.uiFlags2 >> 8) & 1; }
    bool QIsUngendered() const { return (Data.uiFlags2 >> 9) & 1; }
    void SetUngendered(bool);
    bool QCanMoveWhenKnockedDown() const { return (Data.uiFlags2 >> 10) & 1; }
    bool QUsesLargeActorPathing() const { return (Data.uiFlags2 >> 11) & 1; }
    bool QUseSubsegmentDamage() const { return (Data.uiFlags2 >> 12) & 1; }
    bool QDeferKillInFlight() const { return (Data.uiFlags2 >> 13) & 1; }
    bool QCalcCCRotationCenter() const { return !((Data.uiFlags2 >> 14) & 1); }
    bool QAllowProceduralCrashLand() const { return (Data.uiFlags2 >> 15) & 1; }
    bool QDisableWeaponCulling() const { return (Data.uiFlags2 & 0x10000) != 0; }
    bool QUseOptimalSpeeds() const { return (Data.uiFlags2 >> 17) & 1; }
    bool QHasFacialRig() const { return (Data.uiFlags2 >> 18) & 1; }
    void SetHasFacialRig(bool);
    bool QCanUseCrippledLimbs() const { return (Data.uiFlags2 >> 19) & 1; }
    bool QQuadController() const { return (Data.uiFlags2 >> 20) & 1; }
    bool QUseLowPriorityPushable() const { return (Data.uiFlags2 >> 21) & 1; }
    bool QCannotUsePlayableItems() const { return (Data.uiFlags2 >> 22) & 1; }
    float QAccelerateRate() const { return Data.fAccelerate; }
    float QDecelerateRate() const { return Data.fDecelerate; }
    float QAngleAccelerateRate() const { return Data.fAngleAccelerate; }
    float QAngleTolerance() const { return Data.fAngleTolerance; }
    bool QUseVelocityObstacles() const { return Data.uiFlags2 & 1; }
    float QInjuredHealthPercent() const { return Data.fInjuredHealthPercent; }
    RACE_SIZE QRaceSize() const { return Data.eRaceSize; }
    BIPED_OBJECT QHeadObject() const { return Data.eHeadObject; }
    BIPED_OBJECT QHairObject() const { return Data.eHairObject; }
    BIPED_OBJECT QBeardObject() const { return Data.eBeardObject; }
    BIPED_OBJECT QShieldObject() const { return Data.eShieldObject; }
    BIPED_OBJECT QPipboyObject() const { return Data.ePipboyObject; }
    BIPED_OBJECT QBodyObject() const { return Data.eBodyObject; }
    float QAimAngleTolerance() const { return Data.fAimAngleTolerance; }
    void SetAimAngleTolerance(float);
    float QFlightRadius() const { return Data.fFlightRadius; }
    void SetFlightRadius(float);
    const NiPoint3 &QMountOffset() const { return Data.MountOffset; }
    void SetMountOffset(const NiPoint3 &);
    const NiPoint3 &QDismountOffset() const { return Data.DismountOffset; }
    void SetDismountOffset(const NiPoint3 &);
    const NiPoint3 &QMountCameraOffset() const { return Data.MountCameraOffset; }
    void SetMountCameraOffset(const NiPoint3 &);
    void SetHeadAxis(unsigned int);
    BGSAttachParentArray &QAttachParents() { return AttachParents; }
    float QMaxPitch() const { return Data.fMaxPitch; }
    void SetMaxPitch(float);
    float QMaxRoll() const { return Data.fMaxRoll; }
    void SetMaxRoll(float);
    BGSBodyPartData *GetBodyPartData() const;
    void SetBodyPartData(BGSBodyPartData *apData);
    virtual BGSSoundTagComponent *GetSoundTagComponent();
    BGSSoundDescriptorForm *GetSoundForTag(const BSFixedString &arTag) const;
    bool GetMovementTypeDataForMovementType(const BGSMovementType *apMoveType, Movement::TypeData &arRetTypeData) const;
    bool GetMaxSpeedsForMovementType(const BGSMovementType *apMoveType, Movement::MaxSpeeds &arRetMaxSpeeds) const;
    BGSMovementType *GetBaseMovementType(BGSMovementType::BaseMoveType aeMoveType) const;
    bool QSpellAlignedWithNode() const { return (Data.iFlags & 0x10000) ? true : false; }
    void SetDefaultVoiceType(SEX aeSex, BGSVoiceType *apVoiceType);
    bool UseBipedObjectFor1stPerson(BIPED_OBJECT aeBipedObject) { return FillsBipedSlot(aeBipedObject); }
    float GetClampFaceGeoValue();
    float GetClampFaceGeoValue2();
    void SetClampFaceGeoValue(float);
    void SetClampFaceGeoValue2(float);
    TESModel *GetHeadPartModel(SEX aeSex, unsigned int auiIndex);
    BGSTextureSet *GetHeadPartTextureSet(SEX aeSex, unsigned int auiIndex) const;
    const TESModelTri *GetRaceMorph(SEX aeSex, unsigned int auiIndex) const;
    unsigned int QNumHeadParts(SEX) const;
    BGSHeadPart *QDefaultHeadPart(SEX, unsigned int) const;
    BGSHeadPart *GetDefaultHeadPart(SEX aeSex, BGSHeadPart::HeadPartType aeType) const;
    bool AddDefaultHeadPart(SEX aeSex, BGSHeadPart *apHeadPart);
    bool AddDefaultHeadPartSimple(SEX aeSex, BGSHeadPart *apPart);
    void SetDefaultHeadPart(SEX aeSex, unsigned int auiIndex, BGSHeadPart *apHeadPart);
    void RemoveDefaultHeadPart(SEX aeSex, BGSHeadPart *apPart);
    bool GetHasDefaultHeadPart(SEX aeSex, BGSHeadPart *apPart);
    BSTArray<BGSColorForm *> *QAvailableHairColors(SEX aeSex) const {
        if (pFaceRelatedData[aeSex])
            return pFaceRelatedData[aeSex]->pAvailableHairColorsA;
        return 0;
    }
    void AddAvailableHairColor(SEX aeSex, BGSColorForm *apColor);
    BSTArray<TESNPC *> *QAvailableHeadPresets(SEX aeSex) const {
        if (pFaceRelatedData[aeSex])
            return pFaceRelatedData[aeSex]->pPresetNPCsA;
        return 0;
    }
    void AddPresetNPC(SEX aeSex, TESNPC *apNPC);
    BGSColorForm *QDefaultHairColor(SEX aeSex) { return pFaceRelatedData[aeSex] ? pFaceRelatedData[aeSex]->pDefaultHairColor : 0; }
    void SetDefaultHairColor(SEX aeSex, BGSColorForm *apCol);
    BGSTextureSet *QDefaultFaceDetailsTextureSet(SEX aeSex) {
        return pFaceRelatedData[aeSex] ? pFaceRelatedData[aeSex]->pDefaultFaceDetailsTextureSet : 0;
    }
    unsigned int QFaceDetailsTextureSetIndex(SEX, BGSTextureSet *);
    void SetDefaultFaceDetailsTextureSet(SEX aeSex, BGSTextureSet *apSet);
    static int GetHairColor(char aiIndex);
    static const char *GetHairColorName(char aiIndex);
    const char *QHairColorLookupTexture() const { return HairColorLookupTexture.GetTextureName(); }
    const char *QHairColorLookupTextureExt() const;
    bool IsHeadPartInArray(BGSHeadPart *, SEX) const;
    TESModel *GetBodyTextureModel(SEX);
    void SetBodyTextureModel(SEX aeSex, const char *apFilename);
    const char *QBehaviorGraph(SEX aeSex) const { return pBehaviorGraph[aeSex].GetModel(); }
    const BSFixedString &QBehaviorGraphProjectName(SEX) const;
    const BSFixedString &QRootBehaviorGraphName(SEX aeSex) const { return pRootBehaviorGraphName[aeSex]; }
    void InitializeRootBehaviorGraphNames();
    void StripFacegenTextures(NiAVObject *apObj);
    bool GetBodyTextureFileName(TESNPC *, BIPED_OBJECT, char *);
    BGSMaterialType *GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetBloodImpactMaterial(BGSMaterialType *);
    BGSArtObject *GetDismemberBloodArt(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetDismemberBloodArt(BGSArtObject *);
    const BGSTextureSet *GetMeatCapTextureSet(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetMeatCapTextureSet(BGSTextureSet *apTextureSet);
    const BGSTextureSet *GetMeatCollarTextureSet(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
    void SetMeatCollarTextureSet(BGSTextureSet *apTextureSet);
    BGSExplosion *GetOnCrippleExplosion(BGSBodyPart *apBodyPart) const;
    const BGSDebris *GetOnCrippleGenericDebris(BGSBodyPart *apBodyPart) const;
    unsigned char GetOnCrippleGenericDebrisCount(BGSBodyPart *apBodyPart) const;
    float GetOnCrippleGenericDebrisScale(BGSBodyPart *apBodyPart) const;
    BGSImpactDataSet *GetOnCrippleImpactDataSet(BGSBodyPart *apBodyPart) const;
    unsigned char GetOnCrippleDecalCount(BGSBodyPart *apBodyPart) const;
    BGSExplosion *GetDismemberExplosion(BGSBodyPart *apBodyPart) const;
    const BGSDebris *GetDismemberGenericDebris(BGSBodyPart *apBodyPart) const;
    unsigned char GetDismemberGenericDebrisCount(BGSBodyPart *apBodyPart) const;
    float GetDismemberGenericDebrisScale(BGSBodyPart *apBodyPart) const;
    BGSImpactDataSet *GetDismemberImpactDataSet(BGSBodyPart *apBodyPart) const;
    unsigned char GetDismemberDecalCount(BGSBodyPart *apBodyPart) const;
    BGSExplosion *GetExplosion(BGSBodyPart *apBodyPart) const;
    const BGSDebris *GetExplosionGenericDebris(BGSBodyPart *apBodyPart) const;
    unsigned char GetExplosionGenericDebrisCount(BGSBodyPart *apBodyPart) const;
    float GetExplosionGenericDebrisScale(BGSBodyPart *apBodyPart) const;
    BGSImpactDataSet *GetExplosionImpactDataSet(BGSBodyPart *apBodyPart) const;
    unsigned char GetExplosionDecalCount(BGSBodyPart *apBodyPart) const;
    BGSExplosion *GetSubsegmentExplosion() const;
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
    BGSSoundDescriptorForm *QCorpseOpenSound() { return pCorpseOpenSound; }
    void SetCorpseOpenSound(BGSSoundDescriptorForm *apOpenSound) { pCorpseOpenSound = apOpenSound; }
    BGSSoundDescriptorForm *QCorpseCloseSound() { return pCorpseCloseSound; }
    void SetCorpseCloseSound(BGSSoundDescriptorForm *apCloseSound) { pCorpseCloseSound = apCloseSound; }
    const BSTArray<EquipSlotData> &QEquipSlotArray() const { return EquipSlotArray; }
    bool QCanUseEquipSlot(BGSEquipSlot *) const;
    void AddEquipSlot(BGSEquipSlot *apEquipSlot);
    void RemoveEquipSlot(BGSEquipSlot *apEquipSlot);
    const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const {
        return aEquipIndex.QIndex() < EquipSlotArray.QSize() ? EquipSlotArray[aEquipIndex.QIndex()].pEquipSlot : 0;
    }
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot *apEquipSlot) const { return Find(EquipSlotArray, apEquipSlot); }
    unsigned int GetEquipIndexCount() const { return EquipSlotArray.QSize(); }
    const BSFixedString &GetEquipSlotNode(BGSEquipIndex aEquipIndex) const {
        return aEquipIndex.QIndex() < EquipSlotArray.QSize() ? EquipSlotArray[aEquipIndex.QIndex()].EquipSlotNode
               : BSFixedString::QEmptyString();
    }
    void SetUnarmedWeapon(TESObjectWEAP *apWeapon);
    TESObjectWEAP *QUnarmedWeapon() const { return pUnarmedWeapon; }
    bool QCanUseWeaponType(WEAPON_TYPE aeType) const;
    bool QCanUseWeapons() const;
    bool QCanUseMeleeWeapons() const;
    void SetCanUseEquipType(unsigned int auiEquipType, bool abValue);
    bool QCanUseEquipType(unsigned int auiEquipType) const;
    static float GetSexFaceOffset(SEX aeSex) { return aeSex == 0 ? -2.0f : 2.0f; }
    unsigned int GetPhonemeTargetCount() const {
        unsigned int uicount = pPhonemeTargetsA.QSize();
        return uicount == 0 && ((Data.iFlags & 0x2) ? true : false) ? uicount + 43 : uicount;
    }
    const BSFixedString &GetPhonemeString(unsigned int) const;
    const BSTArray<BSFixedString> &GetPhonemeNames() const { return pPhonemeTargetsA; }
    bool QNoKnockedDowns() const { return (Data.iFlags & 0x400000) != 0; }
    bool QCantOpenDoors() const { return (Data.iFlags & 0x100000) != 0; }
    bool QAllowPCDialogue() const { return (Data.iFlags & 0x200000) ? true : false; }
    bool QAllowPickPocket() const { return (Data.iFlags & 0x800000) != 0; }
    void SetXPValue(short);
    short QXPValue() const { return Data.sXPValue; }
    BGSCharacterTint::Template::Entry *AddTintEntry(BGSCharacterTint::Template::Group *, BGSCharacterTint::EntrySlot, const char *);
    BGSCharacterTint::Template::Group *AddTintGroup(SEX aeSex, const char *apName);
    BGSCharacterTint::Template::Groups *GetTintingTemplate(SEX aeSex) {
        return pFaceRelatedData[aeSex] ? pFaceRelatedData[aeSex]->pTintingTemplate : 0;
    }
    BGSCharacterTint::Template::Entry *GetTintingTemplateEntryByID(unsigned short ausID) const;
    void GetApplicableMorphSliders(SEX aeSex, BSScrapArray<unsigned int> &arArrayToFill) const;
    BGSCharacterMorph::Slider &CreateMorphSlider(unsigned int auiSpecifyID);
    void RemoveMorphGroup(BGSCharacterMorph::Group &arGroup);
    void RemoveMorphSlider(BGSCharacterMorph::Slider &);
    BGSCharacterMorph::Slider *GetMorphSlider(unsigned int auiID) const;
    BGSCharacterMorph::Group *GetMorphGroup(SEX aeSex, unsigned int auiIndex) const;
    BGSCharacterMorph::Group *GetMorphGroup(SEX aeSex, const BSFixedString &arcName, bool abCreateIfNotExist);
    BGSCharacterMorph::FacialBoneRegion *CreateFacialBoneRegion(SEX aeSex, unsigned int auiID);
    BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(SEX aeSex, const char *apName) const;
    BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(unsigned int auiID) const;
    SEX GetFacialBoneRegionSex(unsigned int auiID) const;
    BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegionByIndex(SEX aeSex, unsigned int auiIndex) const;
    unsigned int QFacialBoneRegionCount(SEX aeSex) const {
        return pFaceRelatedData[aeSex] &&
               pFaceRelatedData[aeSex]->pFacialBoneRegionsA ? pFaceRelatedData[aeSex]->pFacialBoneRegionsA->QSize() : 0;
    }
    bool RemoveFacialBoneRegion(unsigned int auiID);
    bool CalcFacialBoneTransform(BGSCharacterMorph::Transform &arResult, const BSFixedString &arcBone, unsigned int auiRegionID,
                                 const BGSCharacterMorph::Transform &arWeights, float aIntensity) const;
    unsigned int GetMorphGroupCount(SEX) const;
    const BGSCharacterMorph::Group *GetOwnerMorphGroupForPreset(SEX aeSex, unsigned int aPresetID) const;
    const BGSCharacterMorph::Group *GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const;
    const BGSCharacterMorph::Group *GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const;
    unsigned int GetMorphGroupIndex(SEX aeSex, const BGSCharacterMorph::Group &arGroup) const;
    bool ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound);
    void GetBodyMorphBoneModifierFilename(SEX aeSex, char *apBuffer, unsigned __int64 auiBufferSize) const;
    bool ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound);
    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char *apBuffer,
                                            unsigned __int64 auiBufferSize) const;
    bool ReadFacialBoneRegions(SEX aeSex);
    void GetFacialBoneRegionsFilename(SEX aeSex, char *apBuffer, unsigned __int64 auiBufferSize) const;
    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString &arBoneName) const;
    BGSCharacterMorph::Preset *GetMorphPreset(unsigned int auiID) const;
    NiPoint3 QNeckFatAdjustmentScales(SEX aeSex) const {
        return pFaceRelatedData[aeSex] ? pFaceRelatedData[aeSex]->kNeckFatAdjustmentScales : NiPoint3::ZERO;
    }
    void SetNeckFatAdjustmentScales(SEX aeSex, const NiPoint3 &arkScales) {
        if (!pFaceRelatedData[aeSex])
            pFaceRelatedData[aeSex] = new FaceRelatedData;
        pFaceRelatedData[aeSex]->kNeckFatAdjustmentScales = arkScales;
    }
    const BGSCharacterMorph::FacialBoneRegion *GetNeckFatFacialBoneRegion(SEX aeSex) const {
        return pFaceRelatedData[aeSex] ? pFaceRelatedData[aeSex]->pNeckFatFacialBoneRegion : 0;
    }
    void SetWrinkleMapPath(SEX aSex, const char *apPath);
    const char *GetWrinkleMapPath(SEX aSex) const { return pFaceRelatedData[aSex] ? pFaceRelatedData[aSex]->WrinkleMapPath.QString() : 0; }
    float GetChatterMinValue() const {
        IDLE_CHATTER_VALUE value;
        AllIdleChatterMinMaxMap.GetAt(this, value);
        return value.fMin;
    }
    float GetChatterMaxValue() const {
        IDLE_CHATTER_VALUE value;
        AllIdleChatterMinMaxMap.GetAt(this, value);
        return value.fMax;
    }
    void SetChatterMinValue(float afMin) {
        IDLE_CHATTER_VALUE value;
        AllIdleChatterMinMaxMap.GetAt(this, value);
        if (value.fMax == 0.0f && afMin == 0.0f) {
            AllIdleChatterMinMaxMap.Remove(this);
        } else {
            value.fMin = afMin;
            AllIdleChatterMinMaxMap.SetAt(this, value);
        }
    }
    void SetChatterMaxValue(float afMax) {
        IDLE_CHATTER_VALUE value;
        AllIdleChatterMinMaxMap.GetAt(this, value);
        if (value.fMin == 0.0f && afMax == 0.0f) {
            AllIdleChatterMinMaxMap.Remove(this);
        } else {
            value.fMax = afMax;
            AllIdleChatterMinMaxMap.SetAt(this, value);
        }
    }
    const BSFixedString &GetBipedObjectNameFixedString(BIPED_OBJECT aiIndex) const {
        return aiIndex < 32 && cBipedObjectNameA[aiIndex].QLength() ? cBipedObjectNameA[aiIndex] : strUnknownBipedObjectName;
    }
    const char *GetBipedObjectName(BIPED_OBJECT aiIndex) const { return GetBipedObjectNameFixedString(aiIndex).QString(); }
    unsigned int GetBipedObjectCount();
    static const BSFixedString &QUnnamedBipedObjectString() { return strUnknownBipedObjectName; }
    const ActorValueInfo *QBipedObjectCondition(BIPED_OBJECT aiIndex) const { return aiIndex >= 32 ? 0 : pBipedObjectConditionA[aiIndex]; }
    BGSTextureSet *GetFaceDetailsTextureSet(SEX aeSex, unsigned int auiIndex) const;
    BSTArray<BGSTextureSet *> *QFaceDetailsTextureSets(SEX aeSex) const {
        if (pFaceRelatedData[aeSex])
            return pFaceRelatedData[aeSex]->pFaceDetailsTextureSetsA;
        return 0;
    }
    void SetFaceDetailsTextureSet(SEX aeSex, unsigned int auiIndex, BGSTextureSet *apTextureSet);
    void AddFaceDetailsTextureSet(SEX aeSex, BGSTextureSet *apTextureSet);
    bool GetIsVampire() const;
    const char *GetRaceMorphName() const;
    TESRace *QArmorParentRace() const { return pArmorParentRace; }
#ifndef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const {
        if (cFormEditorID.QString())
            return cFormEditorID.QString();
        return "";
    }
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
    void GetAttackAnimationArray(SEX aeSex, const IKeywordFormBase *apActor, const BSScrapArray<const IKeywordFormBase *> &arEquipmentArray,
                                 BSScrapArray<InteractionUtils::InteractionCombatData> &arAttackAnimationArray) const;
    float CalculateMeleeAttackTime(const TESObjectWEAP *apWeapon) const;
    static void ValidateRaceAnimationData();
    void ValidateAnimationData() const;
    void ValidateAttackData() const;
    static void ValidateRaceStanceData();
    void ValidateStanceData() const;
    TESQuest *QDialogueQuest() const { return pDialogueQuest; }
    void SetDialogueQuest(TESQuest *);
private:
    bool GetMovementTypeSpeedOverrides(const BGSMovementType *apMoveType, Movement::MaxSpeeds &arOutSpeeds) const;
    void SetMovementTypeSpeedOverrides(BGSMovementType *apMoveType, const Movement::MaxSpeeds *apSpeeds);
    TESRace::FaceRelatedData *QFaceRelatedData(SEX);
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY,
                                 QueuedFile *, const TBO_InstanceData *);
public:
    template <class Functor>
    void ForEachHeadPart(const Functor &t, SEX aeSex) const {
        if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pHeadPartsA)
            pFaceRelatedData[aeSex]->pHeadPartsA->ForEach(t);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachMorphGroup(const Functor &t, SEX aeSex) const {
        if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pMorphGroupsA)
            return pFaceRelatedData[aeSex]->pMorphGroupsA->ForEach(t);
        return BSContainer::Continue;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachFacialBoneRegion(const Functor &t, SEX aeSex) const {
        if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pFacialBoneRegionsA)
            return pFaceRelatedData[aeSex]->pFacialBoneRegionsA->ForEach(t);
        return BSContainer::Continue;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachTintGroup(const Functor &t, SEX aeSex) const {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pTintingTemplate)
            eres = pFaceRelatedData[aeSex]->pTintingTemplate->ForEachGroup(t);
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachTintGroupEntry(const Functor &t, SEX aeSex) const {
        BSContainer::ForEachResult eres;
        eres = ForEachTintGroup([&](BGSCharacterTint::Template::Group *apGroup) -> BSContainer::ForEachResult {
            apGroup->ForEachEntry([&](BGSCharacterTint::Template::Entry *apEntry) -> BSContainer::ForEachResult {
                eres = t(apGroup, apEntry);
                return eres;
            });
            return eres;
        }, aeSex);
        return eres;
    }
protected:
    static SettingT<GameSettingCollection> sRaceBodyTextureModelMale;
    static SettingT<GameSettingCollection> sRaceBodyTextureModelFemale;
    static SettingT<GameSettingCollection> fRaceGeneticVariation;
public:
    static const unsigned int uiTypeID = RACE_ID;
private:
    static BSFixedString strUnknownBipedObjectName;
    static BSTHashMap<const TESRace *, IDLE_CHATTER_VALUE> AllIdleChatterMinMaxMap;
protected:
    TESModel pSkeletonModel[2];
    TESModel pSkeletonChargenModel[2];
    RACE_DATA Data;
    float fClampFaceGeoValue;
    float fClampFaceGeoValue2;
    BGSTextureModel pBodyTextureModels[2];
    BGSBehaviorGraphModel pBehaviorGraph[2];
    BSFixedString pRootBehaviorGraphName[2];
    BSFixedString pBehaviorGraphProjectName[2];
    BGSVoiceType *pDefaultVoiceType[2];
    BGSBodyPartData *pBodyPartData;
    BGSSoundTagComponent SoundTagComponent;
    BGSAttachParentArray AttachParents;
private:
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
    BGSMaterialType *pBloodImpactMaterial;
    BGSArtObject *pDismemberBlood;
    BGSTextureSet *pMeatCapTextureSet;
    BGSTextureSet *pMeatCollarTextureSet;
    BGSSoundDescriptorForm *pCorpseOpenSound;
    BGSSoundDescriptorForm *pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    ActorValueInfo *pBipedObjectConditionA[32];
    BSTArray<EquipSlotData> EquipSlotArray;
    unsigned int uiValidEquipTypes;
    TESObjectWEAP *pUnarmedWeapon;
    TESRace *pMorphRace;
    TESRace *pArmorParentRace;
    TESQuest *pDialogueQuest;
    BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;
    BSTArray<BSFixedString> pPhonemeTargetsA;
    BSTHashMap<unsigned int, BGSCharacterMorph::Slider *> MorphSliders;
    BGSMovementType *pBaseMoveTypesA[4];
    TESRace::FaceRelatedData *pFaceRelatedData[2];
    TESRace::BodyMorphData *pBodyMorphData[2];
    TESTexture HairColorLookupTexture;
    TESTexture HairColorLookupTextureExt;
#ifdef BETAVERSION
public:
    void GetMorphGroupNames(SEX aeSex, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arNamesA) const;
#endif
};
