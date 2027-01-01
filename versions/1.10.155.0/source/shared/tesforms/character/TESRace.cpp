#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/tesrace.local.h"
#include "shared/tesforms/gameplay/bgscolorform.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"

extern const char *sexName[2];
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace BGSCharacterMorph { const char *GetWeightComponentName(WeightComponent); }
extern SettingT<GameSettingCollection> iHairColor00;
extern SettingT<GameSettingCollection> iHairColor01;
extern SettingT<GameSettingCollection> iHairColor02;
extern SettingT<GameSettingCollection> iHairColor03;
extern SettingT<GameSettingCollection> iHairColor04;
extern SettingT<GameSettingCollection> iHairColor05;
extern SettingT<GameSettingCollection> iHairColor06;
extern SettingT<GameSettingCollection> iHairColor07;
extern SettingT<GameSettingCollection> iHairColor08;
extern SettingT<GameSettingCollection> iHairColor09;
extern SettingT<GameSettingCollection> iHairColor10;
extern SettingT<GameSettingCollection> iHairColor11;
extern SettingT<GameSettingCollection> iHairColor12;
extern SettingT<GameSettingCollection> iHairColor13;
extern SettingT<GameSettingCollection> iHairColor14;
extern SettingT<GameSettingCollection> iHairColor15;
extern SettingT<GameSettingCollection> sHairColor0;
extern SettingT<GameSettingCollection> sHairColor1;
extern SettingT<GameSettingCollection> sHairColor2;
extern SettingT<GameSettingCollection> sHairColor3;
extern SettingT<GameSettingCollection> sHairColor4;
extern SettingT<GameSettingCollection> sHairColor5;
extern SettingT<GameSettingCollection> sHairColor6;
extern SettingT<GameSettingCollection> sHairColor7;
extern SettingT<GameSettingCollection> sHairColor8;
extern SettingT<GameSettingCollection> sHairColor9;
extern SettingT<GameSettingCollection> sHairColor10;
extern SettingT<GameSettingCollection> sHairColor11;
extern SettingT<GameSettingCollection> sHairColor12;
extern SettingT<GameSettingCollection> sHairColor13;
extern SettingT<GameSettingCollection> sHairColor14;
extern SettingT<GameSettingCollection> sHairColor15;
namespace InteractionUtils {
bool CollectCombatData(const TESRace &arRace, SEX aeSex, const IKeywordFormBase *apActor,
                       const BSScrapArray<const IKeywordFormBase *> &arWeaponA, BSScrapArray<InteractionCombatData> &arCombatData);
}

BGSDefaultObject ActorTypeHuman_DO("ActorTypeHuman_DO", 4, "Keyword - Human");
BGSDefaultObject ActorTypeSynth_DO("ActorTypeSynth_DO", 4, "Keyword - Synth");
BGSDefaultObject ActorTypeTurret_DO("ActorTypeTurret_DO", 4, "Keyword - Turret");
BGSDefaultObject ActorTypeCreatureDLC03_DO("ActorTypeCreatureDLC03_DO", 4, "Keyword - DLC03 Creature");
BGSDefaultObject ActorTypeCreatureNukaWorld_DO("ActorTypeCreatureNukaWorld_DO", 4, "Keyword - Nuka-World Creature");
SettingT<INISettingCollection> bValidateStanceData("bValidateStanceData:Animation", false);

namespace {

bool ValidateHeadPart(BGSHeadPart *apHeadPart, SEX aeSex, TESForm *apOwnerForm) {
    bool bvalid = apHeadPart != nullptr;
    if (apHeadPart) {
        if (apHeadPart->QIsExtraPart()) {
            BSWARNING(WARN_MASTERFILE, "Default hair part %s (%08X) for Race '%s' (%08X) is an extra part and cannot be used.",
                      apHeadPart->GetFormEditorID(), apHeadPart->GetFormID(), apOwnerForm->GetFormEditorID(), apOwnerForm->GetFormID());
            bvalid = false;
        } else if (!apHeadPart->GetIsValidForSex(aeSex)) {
            BSWARNING(WARN_MASTERFILE,
                      "Default hair part %s (%08X) for Race '%s' (%08X) is not valid for gender %s and cannot be used.",
                      apHeadPart->GetFormEditorID(), apHeadPart->GetFormID(), apOwnerForm->GetFormEditorID(), apOwnerForm->GetFormID(),
                      aeSex == SEX_MALE ? "male" : "female");
            bvalid = false;
        }
    }
    return bvalid;
}

}  // namespace

SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
BGSDefaultObject ChargenOptionSortedList_DO("ChargenOptionSortedList", 94, "A sorted list of every option available in chargen");

namespace {

AgeTextureSetLoadStruct::AgeTextureSetLoadStruct() {
    uiAge = 0;
    uiTextureSetID = 0;
    uiSexIndex = 0;
}

}  // namespace

BSFixedString TESRace::strUnknownBipedObjectName("Unnamed");

TESRace::TESRace() {
    SetFormType(RACE_ID);
    TESRace::InitializeData();
}

TESRace::~TESRace() {
    TESRace::ClearData();
}

void TESRace::SetDefaultVoiceType(SEX aeSex, BGSVoiceType *apVoiceType) {
    if (!apVoiceType)
        pDefaultVoiceType[aeSex] = BGSVoiceType::QDefaultVoiceType(aeSex);
    else
        pDefaultVoiceType[aeSex] = apVoiceType;
}

BGSBodyPartData *TESRace::GetBodyPartData() const {
    return pBodyPartData ? pBodyPartData : BGSBodyPartData::pDefaultBodyPartData;
}

void TESRace::SetBodyPartData(BGSBodyPartData *apData) {
    pBodyPartData = apData;
}

void TESRace::SetDefaultHairColor(SEX aeSex, BGSColorForm *apCol) {
    if (apCol && !pFaceRelatedData[aeSex])
        pFaceRelatedData[aeSex] = new TESRace::FaceRelatedData;
    if (pFaceRelatedData[aeSex])
        pFaceRelatedData[aeSex]->pDefaultHairColor = apCol;
}

void TESRace::SetDefaultFaceDetailsTextureSet(SEX aeSex, BGSTextureSet *apSet) {
    if (apSet && !pFaceRelatedData[aeSex])
        pFaceRelatedData[aeSex] = new TESRace::FaceRelatedData;
    if (pFaceRelatedData[aeSex])
        pFaceRelatedData[aeSex]->pDefaultFaceDetailsTextureSet = apSet;
}

TESModel *TESRace::GetHeadPartModel(SEX aeSex, unsigned int auiIndex) {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pHeadPartsA && auiIndex < pFaceRelatedData[aeSex]->pHeadPartsA->QSize() &&
        (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex])
        return (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex];
    return 0;
}

const TESModelTri *TESRace::GetRaceMorph(SEX aeSex, unsigned int auiIndex) const {
    const TESModelTri *pret = nullptr;
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pHeadPartsA && auiIndex < pFaceRelatedData[aeSex]->pHeadPartsA->QSize()) {
        BGSHeadPart *ppart = pFaceRelatedData[aeSex]->pHeadPartsA->GetAt(auiIndex);
        if (ppart)
            pret = ppart->QMorph(BGSHeadPart::RaceMorph);
    }
    return pret;
}

void TESRace::SetBodyTextureModel(SEX aeSex, const char *apFilename) {
    if (aeSex == SEX_MALE || aeSex == SEX_FEMALE)
        pBodyTextureModels[aeSex].SetModel(apFilename);
}

BGSTextureSet *TESRace::GetHeadPartTextureSet(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pHeadPartsA && auiIndex < pFaceRelatedData[aeSex]->pHeadPartsA->QSize() &&
        (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex])
        return (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex]->QTextureSet();
    return 0;
}

int TESRace::GetHairColor(char aiIndex) {
    switch (aiIndex) {
    case 0:
        return iHairColor00.Int();
    case 1:
        return iHairColor01.Int();
    case 2:
        return iHairColor02.Int();
    case 3:
        return iHairColor03.Int();
    case 4:
        return iHairColor04.Int();
    case 5:
        return iHairColor05.Int();
    case 6:
        return iHairColor06.Int();
    case 7:
        return iHairColor07.Int();
    case 8:
        return iHairColor08.Int();
    case 9:
        return iHairColor09.Int();
    case 10:
        return iHairColor10.Int();
    case 11:
        return iHairColor11.Int();
    case 12:
        return iHairColor12.Int();
    case 13:
        return iHairColor13.Int();
    case 14:
        return iHairColor14.Int();
    case 15:
        return iHairColor15.Int();
    }
    return 0;
}

const char *TESRace::GetHairColorName(char aiIndex) {
    switch (aiIndex) {
    case 0:
        return sHairColor0.String();
    case 1:
        return sHairColor1.String();
    case 2:
        return sHairColor2.String();
    case 3:
        return sHairColor3.String();
    case 4:
        return sHairColor4.String();
    case 5:
        return sHairColor5.String();
    case 6:
        return sHairColor6.String();
    case 7:
        return sHairColor7.String();
    case 8:
        return sHairColor8.String();
    case 9:
        return sHairColor9.String();
    case 10:
        return sHairColor10.String();
    case 11:
        return sHairColor11.String();
    case 12:
        return sHairColor12.String();
    case 13:
        return sHairColor13.String();
    case 14:
        return sHairColor14.String();
    case 15:
        return sHairColor15.String();
    }
    return nullptr;
}

bool TESRace::GetMovementTypeDataForMovementType(const BGSMovementType *apMoveType, Movement::TypeData &arRetTypeData) const {
    bool bret = apMoveType != 0;
    if (bret) {
        arRetTypeData.TypeName = apMoveType->QTypeName();
        arRetTypeData.fFloatHeight = apMoveType->QFloatHeight();
        arRetTypeData.fFlightAngleGain = apMoveType->QFlightAngleGain();
        bret = GetMaxSpeedsForMovementType(apMoveType, arRetTypeData.DefaultData);
    }
    return bret;
}

bool TESRace::GetMaxSpeedsForMovementType(const BGSMovementType *apMoveType, Movement::MaxSpeeds &arRetMaxSpeeds) const {
    bool bret = apMoveType != 0;
    bool bResult = bret && !GetMovementTypeSpeedOverrides(apMoveType, arRetMaxSpeeds);
    if (bResult)
        arRetMaxSpeeds = apMoveType->QDefaultMaxSpeeds();
    return bret;
}

BGSMovementType *TESRace::GetBaseMovementType(BGSMovementType::BaseMoveType aeMoveType) const {
    if (!pBaseMoveTypesA[aeMoveType])
        return BGSMovementType::GetDefaultMovementType(aeMoveType);
    return pBaseMoveTypesA[aeMoveType];
}

void TESRace::AddEquipSlot(BGSEquipSlot *apEquipSlot) {
    unsigned int uiindex = Find(EquipSlotArray, apEquipSlot);
    if (uiindex == 0xFFFFFFFF) {
        if (EquipSlotArray.QSize() + 1 < 16) {
            EquipSlotArray.Add(apEquipSlot);
        } else {
            BSWARNING(WARN_FORMS,
                      "Race '%s' (%08X) failed to add equip slot '%s' (%08X) because it already has the maximum number of equip slots(%i)",
                      GetFormEditorID(), GetFormID(), apEquipSlot->GetFormEditorID(), apEquipSlot->GetFormID(), 16);
        }
    }
}

void TESRace::RemoveEquipSlot(BGSEquipSlot *apEquipSlot) {
    unsigned int uiindex = Find(EquipSlotArray, apEquipSlot);
    if (uiindex < 0xFFFFFFFF)
        EquipSlotArray.Remove(uiindex);
}

void TESRace::SetUnarmedWeapon(TESObjectWEAP *apWeapon) {
    pUnarmedWeapon = apWeapon;
}

bool TESRace::QCanUseWeaponType(WEAPON_TYPE aeType) const {
    return (uiValidEquipTypes & (1 << aeType)) != 0;
}

bool TESRace::QCanUseWeapons() const {
    return (uiValidEquipTypes & 0x1FE) > 0;
}

bool TESRace::QCanUseMeleeWeapons() const {
    return (uiValidEquipTypes & 0x7E) > 0;
}

void TESRace::SetCanUseEquipType(unsigned int auiEquipType, bool abValue) {
    if (abValue)
        uiValidEquipTypes |= 1 << auiEquipType;
    else
        uiValidEquipTypes &= ~(1 << auiEquipType);
}

bool TESRace::QCanUseEquipType(unsigned int auiEquipType) const {
    return (uiValidEquipTypes & (1 << auiEquipType)) != 0;
}

BGSTextureSet *TESRace::GetFaceDetailsTextureSet(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pFaceDetailsTextureSetsA &&
        auiIndex < pFaceRelatedData[aeSex]->pFaceDetailsTextureSetsA->QSize())
        return (*pFaceRelatedData[aeSex]->pFaceDetailsTextureSetsA)[auiIndex];
    return 0;
}

void TESRace::GetAttackAnimationArray(SEX aeSex, const IKeywordFormBase *apActor,
                                      const BSScrapArray<const IKeywordFormBase *> &arEquipmentArray,
                                      BSScrapArray<InteractionUtils::InteractionCombatData> &arAttackAnimationArray) const {
    InteractionUtils::CollectCombatData(*this, aeSex, apActor, arEquipmentArray, arAttackAnimationArray);
}

namespace {

#ifdef BETAVERSION
BSFixedString WeaponAttackEventToIgnoreWarningsSC("meleeAttackShredder");
#endif

}  // namespace

BGSCharacterTint::Template::Entry *TESRace::GetTintingTemplateEntryByID(unsigned short ausID) const {
    BGSCharacterTint::Template::Entry *pret = nullptr;
    for (unsigned int s = 0; !pret && s < SEX_COUNT; ++s) {
        ForEachTintGroupEntry(
            [&](BGSCharacterTint::Template::Group *, BGSCharacterTint::Template::Entry *apEntry) -> BSContainer::ForEachResult {
                if (apEntry->QID() == ausID)
                    pret = apEntry;
                return pret ? BSContainer::Stop : BSContainer::Continue;
            },
            static_cast<SEX>(s));
    }
    return pret;
}

TESRace::FaceRelatedData::~FaceRelatedData() {
    delete pTintingTemplate;
    delete pFaceDetailsTextureSetsA;
    delete pPresetNPCsA;
    delete pAvailableHairColorsA;
    delete pHeadPartsA;
    delete pMorphGroupsA;
    delete pFacialBoneRegionsA;
}

bool TESRace::FaceRelatedData::GetHasData() {
    return (pTintingTemplate && pTintingTemplate->QSize() > 0) || (pFaceDetailsTextureSetsA && pFaceDetailsTextureSetsA->QSize() > 0) ||
           (pPresetNPCsA && pPresetNPCsA->QSize() > 0) || (pAvailableHairColorsA && pAvailableHairColorsA->QSize() > 0) ||
           pDefaultHairColor || pDefaultFaceDetailsTextureSet || (pHeadPartsA && pHeadPartsA->QSize() > 0) ||
           (pMorphGroupsA && pMorphGroupsA->QSize() > 0) || kNeckFatAdjustmentScales != NiPoint3::ZERO;
}

bool TESRace::GetHasDefaultHeadPart(SEX aeSex, BGSHeadPart *apPart) {
    bool bret = false;
    FaceRelatedData *h = pFaceRelatedData[aeSex];
    if (h && h->pHeadPartsA) {
        unsigned int uiindex = h->pHeadPartsA->QSize();
        unsigned int res = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiindex && res == 0xFFFFFFFF; ++i) {
            if ((&h->pHeadPartsA->GetFirst())[i] == apPart)
                res = i;
        }
        if (res < 0xFFFFFFFF)
            bret = true;
    }
    return bret;
}

BGSMaterialType *TESRace::GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeLimb) const {
    BGSMaterialType *pret = pBloodImpactMaterial;
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE) {
        BGSBodyPartData *pdata = pBodyPartData;
        BGSBodyPartData *base = BGSBodyPartData::pDefaultBodyPartData;
        if (pdata)
            base = pdata;
        if (base) {
            BGSBodyPart *ppart = base->GetBodyPart(aeLimb);
            if (ppart) {
                BGSMaterialType *pMaterialType = static_cast<BGSMaterialType *>(ppart->QBloodImpactMaterial());
                if (pMaterialType)
                    pret = pMaterialType;
            }
        }
    }
    return pret;
}

void TESRace::SetMeatCapTextureSet(BGSTextureSet *apTextureSet) {
    pMeatCapTextureSet = apTextureSet;
}

void TESRace::SetMeatCollarTextureSet(BGSTextureSet *apTextureSet) {
    pMeatCollarTextureSet = apTextureSet;
}

BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable> *TESRace::GetBoneBaseScales(SEX aeSex) const {
    BodyMorphData *pRet = 0;
    if (aeSex == SEX_FEMALE) {
        if (!*(!aeSex || aeSex == SEX_FEMALE ? &pBodyMorphData[aeSex] : 0) || !(*(!aeSex
            || aeSex == SEX_FEMALE ? &pBodyMorphData[aeSex] : 0))->BoneBaseScales.QSize())
            aeSex = SEX_MALE;
    }
    if (pBodyMorphData[aeSex])
        pRet = pBodyMorphData[aeSex];
    return &pRet->BoneBaseScales;
}

BGSExplosion *TESRace::GetSubsegmentExplosion() const {
    return Data.pSubsegmentExplosion;
}

BGSCharacterMorph::Preset *TESRace::GetMorphPreset(unsigned int auiID) const {
    BGSCharacterMorph::Preset *pret = nullptr;
    for (unsigned int i = 0; !pret && i < SEX_COUNT; ++i) {
        ForEachMorphGroup(
            [&](BGSCharacterMorph::Group *apGroup) -> BSContainer::ForEachResult {
                for (BGSCharacterMorph::Preset &preset : apGroup->PresetsA) {
                    if (preset.QID() == auiID) {
                        pret = &preset;
                        break;
                    }
                }
                return pret ? BSContainer::Stop : BSContainer::Continue;
            },
            static_cast<SEX>(i));
    }
    return pret;
}

BGSCharacterMorph::Group *TESRace::GetMorphGroup(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pMorphGroupsA && auiIndex < pFaceRelatedData[aeSex]->pMorphGroupsA->QSize())
        return (*pFaceRelatedData[aeSex]->pMorphGroupsA)[auiIndex];
    return 0;
}

const BGSCharacterMorph::Group *TESRace::GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const {
    const BGSCharacterMorph::Group *pret = nullptr;
    for (unsigned int i = 0; !pret && i < SEX_COUNT; ++i) {
        ForEachMorphGroup(
            [&](BGSCharacterMorph::Group *apGroup) -> BSContainer::ForEachResult {
                for (BGSCharacterMorph::Preset &preset : apGroup->PresetsA) {
                    if (preset.QID() == auiPresetID) {
                        pret = apGroup;
                        break;
                    }
                }
                return pret ? BSContainer::Stop : BSContainer::Continue;
            },
            static_cast<SEX>(i));
    }
    return pret;
}

const BGSCharacterMorph::Group *TESRace::GetOwnerMorphGroupForPreset(SEX aeSex, unsigned int aPresetID) const {
    const BGSCharacterMorph::Group *pret = nullptr;
    ForEachMorphGroup(
        [&](BGSCharacterMorph::Group *apGroup) -> BSContainer::ForEachResult {
            for (BGSCharacterMorph::Preset &preset : apGroup->PresetsA) {
                if (preset.QID() == aPresetID) {
                    pret = apGroup;
                    break;
                }
            }
            return pret ? BSContainer::Stop : BSContainer::Continue;
        },
        aeSex);
    return pret;
}

const BGSCharacterMorph::Group *TESRace::GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const {
    const BGSCharacterMorph::Group *pret = nullptr;
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pMorphGroupsA) {
        for (const BGSCharacterMorph::Group *pgroup : *pFaceRelatedData[aeSex]->pMorphGroupsA) {
            if (Find(pgroup->SlidersA, auiSliderID) != 0xFFFFFFFF) {
                pret = pgroup;
                break;
            }
        }
    }
    return pret;
}

unsigned int TESRace::GetMorphGroupIndex(SEX aeSex, const BGSCharacterMorph::Group &arGroup) const {
    unsigned int uiindex = 0xFFFFFFFF;
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pMorphGroupsA)
        uiindex = Find(*pFaceRelatedData[aeSex]->pMorphGroupsA, &arGroup);
    return uiindex;
}

void TESRace::GetApplicableMorphSliders(SEX aeSex, BSScrapArray<unsigned int> &arArrayToFill) const {
    arArrayToFill.Clear(true);
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pMorphGroupsA) {
        for (BGSCharacterMorph::Group *pgroup : *pFaceRelatedData[aeSex]->pMorphGroupsA)
            pgroup->SlidersA.AppendTo(arArrayToFill);
    }
}

BGSSoundTagComponent *TESRace::GetSoundTagComponent() {
    return &SoundTagComponent;
}

BGSSoundDescriptorForm *TESRace::GetSoundForTag(const BSFixedString &arTag) const {
    return SoundTagComponent.LookupTag(arTag);
}

void TESRace::GetBodyMorphBoneModifierFilename(SEX aeSex, char *apBuffer, unsigned __int64 auiBufferSize) const {
    BSsprintf(apBuffer, auiBufferSize, "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt", GetFormEditorID(),
        sexName[aeSex]);
}

void TESRace::GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char *apBuffer,
                                                 unsigned __int64 auiBufferSize) const {
    BSsprintf(apBuffer, auiBufferSize, "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneScales%s%s.txt", GetFormEditorID(),
        sexName[aeSex], BGSCharacterMorph::GetWeightComponentName(aeComponent));
}

void TESRace::GetFacialBoneRegionsFilename(SEX aeSex, char *apBuffer, unsigned __int64 auiBufferSize) const {
    BSsprintf(apBuffer, auiBufferSize, "Meshes\\Actors\\Character\\CharacterAssets\\%sFacialBoneRegions%s.txt", GetFormEditorID(),
        sexName[aeSex]);
}

const NiPoint3 &TESRace::GetWeight(SEX aeSex) const {
    if (aeSex >= SEX_MALE && aeSex <= SEX_FEMALE)
        return Data.kWeight[aeSex];
    return TESNPC::QDefaultMorphWeight();
}

BGSCharacterMorph::FacialBoneRegion *TESRace::GetFacialBoneRegion(unsigned int auiID) const {
    BGSCharacterMorph::FacialBoneRegion *pret = nullptr;
    for (unsigned int i = 0; !pret && i < SEX_COUNT; ++i) {
        ForEachFacialBoneRegion(
            [&](BGSCharacterMorph::FacialBoneRegion *apRegion) -> BSContainer::ForEachResult {
                if (apRegion->QID() == auiID)
                    pret = apRegion;
                return pret ? BSContainer::Stop : BSContainer::Continue;
            },
            static_cast<SEX>(i));
    }
    return pret;
}

SEX TESRace::GetFacialBoneRegionSex(unsigned int auiID) const {
    SEX ret = SEX_COUNT;
    for (unsigned int i = 0; ret == SEX_COUNT && i < SEX_COUNT; ++i) {
        ForEachFacialBoneRegion(
            [&](BGSCharacterMorph::FacialBoneRegion *apRegion) -> BSContainer::ForEachResult {
                if (apRegion->QID() == auiID)
                    ret = static_cast<SEX>(i);
                return ret != SEX_COUNT ? BSContainer::Stop : BSContainer::Continue;
            },
            static_cast<SEX>(i));
    }
    return ret;
}

BGSCharacterMorph::FacialBoneRegion *TESRace::GetFacialBoneRegionByIndex(SEX aeSex, unsigned int auiIndex) const {
    BGSCharacterMorph::FacialBoneRegion *pret = nullptr;
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pFacialBoneRegionsA) {
        if (auiIndex < pFaceRelatedData[aeSex]->pFacialBoneRegionsA->QSize())
            pret = pFaceRelatedData[aeSex]->pFacialBoneRegionsA->GetAt(auiIndex);
    }
    return pret;
}

BGSCharacterMorph::FacialBoneRegion *TESRace::GetFacialBoneRegion(SEX aeSex, const char *apName) const {
    BGSCharacterMorph::FacialBoneRegion *pret = nullptr;
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pFacialBoneRegionsA) {
        for (BGSCharacterMorph::FacialBoneRegion *pregion : *pFaceRelatedData[aeSex]->pFacialBoneRegionsA) {
            if (BSstricmp(apName, pregion->QName()) == 0) {
                pret = pregion;
                break;
            }
        }
    }
    return pret;
}

bool TESRace::RemoveFacialBoneRegion(unsigned int auiID) {
    bool bremoved = false;
    for (unsigned int i = 0; !bremoved && i < SEX_COUNT; ++i) {
        if (pFaceRelatedData[i] && pFaceRelatedData[i]->pFacialBoneRegionsA) {
            pFaceRelatedData[i]->pFacialBoneRegionsA->ConditionalRemove(
                [&](BGSCharacterMorph::FacialBoneRegion *apRegion, bool &arbRemove) -> BSContainer::ForEachResult {
                    arbRemove = apRegion->QID() == auiID;
                    bremoved = arbRemove;
                    return bremoved ? BSContainer::Stop : BSContainer::Continue;
                });
        }
    }
    return bremoved;
}

void TESRace::SetWrinkleMapPath(SEX aSex, const char *apPath) {
    TESRace::FaceRelatedData *pFaceRelatedData2 = pFaceRelatedData[aSex];
    if (!pFaceRelatedData[aSex]) {
        TESRace::FaceRelatedData *pFaceRelatedData3 = new TESRace::FaceRelatedData;
        pFaceRelatedData[aSex] = pFaceRelatedData3;
        pFaceRelatedData2 = pFaceRelatedData3;
    }
    pFaceRelatedData2->WrinkleMapPath << apPath;
}
