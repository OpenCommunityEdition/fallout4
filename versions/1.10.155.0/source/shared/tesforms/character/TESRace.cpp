#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/tesrace.local.h"
#include "shared/tesforms/gameplay/bgscolorform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"

namespace InteractionUtils { bool CollectCombatData(const TESRace &, SEX, const IKeywordFormBase *, const BSScrapArray<const IKeywordFormBase *> &, BSScrapArray<InteractionCombatData> &); }
extern const char *sexName[2];
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace BGSCharacterMorph { const char *GetWeightComponentName(WeightComponent); }

SettingT<INISettingCollection> bValidateStanceData("bValidateStanceData:Animation", false);
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);

namespace {

AgeTextureSetLoadStruct::AgeTextureSetLoadStruct() {
    uiAge = 0;
    uiTextureSetID = 0;
    uiSexIndex = 0;
}

}  // namespace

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

BGSTextureSet *TESRace::GetHeadPartTextureSet(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pHeadPartsA && auiIndex < pFaceRelatedData[aeSex]->pHeadPartsA->QSize() &&
        (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex])
        return (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex]->QTextureSet();
    return 0;
}

BGSMovementType *TESRace::GetBaseMovementType(BGSMovementType::BaseMoveType aeMoveType) const {
    if (!pBaseMoveTypesA[aeMoveType])
        return BGSMovementType::GetDefaultMovementType(aeMoveType);
    return pBaseMoveTypesA[aeMoveType];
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

void TESRace::SetMeatCapTextureSet(BGSTextureSet *apTextureSet) {
    pMeatCapTextureSet = apTextureSet;
}

void TESRace::SetMeatCollarTextureSet(BGSTextureSet *apTextureSet) {
    pMeatCollarTextureSet = apTextureSet;
}

BGSExplosion *TESRace::GetSubsegmentExplosion() const {
    return Data.pSubsegmentExplosion;
}

BGSCharacterMorph::Group *TESRace::GetMorphGroup(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pMorphGroupsA && auiIndex < pFaceRelatedData[aeSex]->pMorphGroupsA->QSize())
        return (*pFaceRelatedData[aeSex]->pMorphGroupsA)[auiIndex];
    return 0;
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
