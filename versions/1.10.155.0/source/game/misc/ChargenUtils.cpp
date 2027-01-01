#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/misc/chargenutils.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgscolorform.h"

namespace BSRandom { float FloatNeg1To1(); }
namespace { bool CopyNPCFaceDataToActor(Actor &, const TESNPC *); }

SettingT<INISettingCollection> uiMaxNumberFaceGenDetailsTextures("uiMaxNumberFaceGenDetailsTextures:FaceGen", 128u);

namespace {

bool GetFaceExtraSlotUsesColors(BGSCharacterTint::EntrySlot aSlot) {
    bool bResult = false;
    if (static_cast<unsigned int>(aSlot - 7) <= 6 || aSlot == BGSCharacterTint::Slot_Cheek_Color_Lower)
        bResult = true;
    return bResult;
}

}  // namespace

void BGSChargenUtils::RandomizeAll() {
    RandomizeHead();
    for (unsigned int i = 0; i < 5; ++i) {
        pTargetNPC->SetBodyMorphRegionValue(static_cast<BGSCharacterMorph::BODY_MORPH_REGION>(i), BSRandom::FloatNeg1To1());
        pTargetNPC->AddChange(0x4000);
        bNeedsBodyUpdate = true;
    }
    pTargetNPC->AddChange(0x4000);
    RandomizeFacialBoneRegions();
    pTargetNPC->AddChange(2048);
    pTargetNPC->AddChange(0x4000);
}

void BGSChargenUtils::ResetAll() {
    ResetHead();
    for (unsigned int i = 0; i < 5; ++i) {
        pTargetNPC->SetBodyMorphRegionValue(static_cast<BGSCharacterMorph::BODY_MORPH_REGION>(i), 0.0f);
        pTargetNPC->AddChange(0x4000);
        bNeedsBodyUpdate = true;
    }
    ResetFacialBoneRegions();
    pTargetNPC->AddChange(2048);
    pTargetNPC->AddChange(0x4000);
}

namespace {

void ForceFullUpdateHelper(Actor &arActor) {
    arActor.Reset3D(false, 0, true, 0);
}

}  // namespace

void BGSChargenUtils::CopyToActor(Actor &arCopyTo) {
    CopyNPCFaceDataToActor(arCopyTo, pTargetNPC);
}

void BGSChargenUtils::SetWeight(const NiPoint3 &arkWeight) {
    pTargetNPC->SetMorphWeight(arkWeight);
    pTargetNPC->AddChange(0x4000);
    bNeedsBodyUpdate = true;
}

const NiPoint3 &BGSChargenUtils::GetWeight() const {
    return pTargetNPC->QMorphWeight();
}

float BGSChargenUtils::GetBodyMorphOffsetFromTriangleCoord(NiPoint2 &aTriCoord) {
    float fValue = aTriCoord.x <= 0.5f ? aTriCoord.x - aTriCoord.y * 0.25f : aTriCoord.x * 1.5f - aTriCoord.y * 0.25f - 0.25f;
    if (fValue <= 1.0f) {
        if (fValue >= 0.0f)
            return fValue;
        return 0.0f;
    }
    return 1.0f;
}

void BGSChargenUtils::SetHairColor(unsigned int auiIndex) {
    if (auiIndex < HairColorsA.QSize() && HairColorsA[auiIndex]) {
        pTargetNPC->SetHairColor(HairColorsA[auiIndex]);
        pTargetNPC->AddChange(2048);
        bNeedsFullUpdate = true;
    }
}

void BGSChargenUtils::SetComplexion(unsigned int auiIndex) {
    if (auiIndex < pComplexionsA->QSize() && (*pComplexionsA)[auiIndex]) {
        pTargetNPC->SetFaceDetails((*pComplexionsA)[auiIndex]);
        pTargetNPC->AddChange(2048);
        bNeedsFaceUpdate = true;
    }
}

BGSHeadPart::HeadPartType BGSChargenUtils::GetHeadPartTypeFromFacialRegion(unsigned int auiRegionID) const {
    BGSCharacterMorph::FacialBoneRegion *pFacialBoneRegion = pTargetNPC->GetFormRace()->GetFacialBoneRegion(auiRegionID);
    if (pFacialBoneRegion)
        return pFacialBoneRegion->QAssociatedHeadPartType();
    return BGSHeadPart::HeadPartCount;
}

float BGSChargenUtils::GetBodyMorphRegionValue(unsigned int auiIndex) const {
    return pTargetNPC->GetBodyMorphRegionValue(static_cast<BGSCharacterMorph::BODY_MORPH_REGION>(auiIndex));
}

void BGSChargenUtils::SetBodyMorphRegionValue(unsigned int auiIndex, float afValue) {
    pTargetNPC->SetBodyMorphRegionValue(static_cast<BGSCharacterMorph::BODY_MORPH_REGION>(auiIndex), afValue);
    pTargetNPC->AddChange(0x4000);
    bNeedsBodyUpdate = true;
}

void BGSChargenUtils::ResetBodyMorphRegions() {
    for (unsigned int i = 0; i < 5; ++i) {
        pTargetNPC->SetBodyMorphRegionValue(static_cast<BGSCharacterMorph::BODY_MORPH_REGION>(i), 0.0f);
        pTargetNPC->AddChange(0x4000);
        bNeedsBodyUpdate = true;
    }
}

void BGSChargenUtils::RandomizeBodyMorphRegions() {
    for (unsigned int i = 0; i < 5; ++i) {
        pTargetNPC->SetBodyMorphRegionValue(static_cast<BGSCharacterMorph::BODY_MORPH_REGION>(i), BSRandom::FloatNeg1To1());
        pTargetNPC->AddChange(0x4000);
        bNeedsBodyUpdate = true;
    }
    pTargetNPC->AddChange(0x4000);
}

unsigned int BGSChargenUtils::GetFacialBoneRegionID(unsigned int auiIndex) const {
    BGSCharacterMorph::FacialBoneRegion *pFacialBoneRegionByIndex =
        pTargetNPC->GetFormRace()->GetFacialBoneRegionByIndex(pTargetNPC->GetSex(), auiIndex);
    if (pFacialBoneRegionByIndex)
        return pFacialBoneRegionByIndex->QID();
    return 0xFFFFFFFF;
}

const char *BGSChargenUtils::GetFacialBoneRegionName(unsigned int auiID) const {
    BGSCharacterMorph::FacialBoneRegion *pFacialBoneRegion = pTargetNPC->GetFormRace()->GetFacialBoneRegion(auiID);
    if (pFacialBoneRegion)
        return pFacialBoneRegion->QNameAsLocalizedString().QString();
    return 0;
}

void BGSChargenUtils::ResetFacialBoneRegion(unsigned int auiID) {
    BGSCharacterMorph::Transform kTransform;
    kTransform.kPosition = NiPoint3::ZERO;
    kTransform.kRotation = NiPoint3::ZERO;
    kTransform.kScale = NiPoint3::ZERO;
    pTargetNPC->SetFacialBoneRegionTransform(auiID, kTransform);
    bNeedsFaceUpdate = true;
    pTargetNPC->AddChange(2048);
}

void BGSChargenUtils::ResetFacialMorphSliders() {
    pTargetNPC->ResetMorphSliderValues();
    bNeedsFullUpdate = true;
}

unsigned int BGSChargenUtils::GetSkinToneColorCount() const {
    if (pSkinToneCustomizationPalette)
        return pSkinToneCustomizationPalette->QColorValues().QSize();
    return 0;
}

BGSColorForm *BGSChargenUtils::GetSkinToneColor(unsigned int auiIndex) const {
    if (pSkinToneCustomizationPalette && auiIndex < pSkinToneCustomizationPalette->QColorValues().QSize())
        return pSkinToneCustomizationPalette->QColorValues()[auiIndex].pColor;
    return 0;
}

unsigned int BGSChargenUtils::GetFacePartCustomizationGroupCount() const {
    return FacePartCustomizationGroupsA.QSize();
}

const BGSCharacterTint::Template::Entry *BGSChargenUtils::GetFacePartCustomizationTemplateEntry(unsigned int auiGroupIndex,
    unsigned int auiEntryIndex) const {
    if (auiGroupIndex < FacePartCustomizationGroupEntriesA.QSize() &&
        auiEntryIndex < FacePartCustomizationGroupEntriesA[auiGroupIndex]->QSize())
        return (*FacePartCustomizationGroupEntriesA[auiGroupIndex])[auiEntryIndex];
    return 0;
}

unsigned int BGSChargenUtils::GetFacePartCustomizationEntryCount(unsigned int auiGroupIndex) const {
    if (auiGroupIndex < FacePartCustomizationGroupEntriesA.QSize())
        return FacePartCustomizationGroupEntriesA[auiGroupIndex]->QSize();
    return 0;
}

BGSCharacterTint::EntrySlot BGSChargenUtils::GetFacePartCustomizationEntrySlot(unsigned int auiGroupIndex,
                                                                               unsigned int auiEntryIndex) const {
    if (auiGroupIndex < FacePartCustomizationGroupEntriesA.QSize() &&
        auiEntryIndex < FacePartCustomizationGroupEntriesA[auiGroupIndex]->QSize() &&
        (*FacePartCustomizationGroupEntriesA[auiGroupIndex])[auiEntryIndex])
        return (*FacePartCustomizationGroupEntriesA[auiGroupIndex])[auiEntryIndex]->QSlot();
    return BGSCharacterTint::Slot_Count;
}

unsigned int BGSChargenUtils::GetFaceExtraGroupCount() const {
    return FaceExtraEntriesA.QSize();
}

unsigned int BGSChargenUtils::GetFaceExtraCount(unsigned int aGroupIndex) const {
    if (aGroupIndex < FaceExtraGroupsA.QSize())
        return FaceExtraEntriesA[aGroupIndex]->QSize();
    return 0;
}

void BGSChargenUtils::ClearUndoData() {
    kUndoData.eType = UNDO_NONE;
    kUndoData.uiFeatureIndex = 0xFFFFFFFF;
    kUndoData.uiTargetID = 0xFFFFFFFF;
    kUndoData.fFeatureModifier = 0.0f;
}

void BGSChargenUtils::CreateUndoPoint(BGSChargenUtils::UndoType aeType, unsigned int auiTargetRegion) {
    CreatePoint(kUndoData, aeType, auiTargetRegion);
}

void BGSChargenUtils::Undo() {
    RestorePoint(kUndoData);
}

void BGSChargenUtils::ClearSaveData() {
    kSaveData.eType = UNDO_NONE;
    kSaveData.uiFeatureIndex = 0xFFFFFFFF;
    kSaveData.uiTargetID = 0xFFFFFFFF;
    kSaveData.fFeatureModifier = 0.0f;
}

void BGSChargenUtils::CreateSavePoint(BGSChargenUtils::UndoType aeType, unsigned int auiTargetRegion) {
    CreatePoint(kSaveData, aeType, auiTargetRegion);
}

void BGSChargenUtils::Load() {
    RestorePoint(kSaveData);
}

void BGSChargenUtils::ClearPoint(BGSChargenUtils::UndoData &arData) {
    arData.eType = UNDO_NONE;
    arData.uiFeatureIndex = 0xFFFFFFFF;
    arData.uiTargetID = 0xFFFFFFFF;
    arData.fFeatureModifier = 0.0f;
}

void BGSChargenUtils::RevertCharacter() {
    CopyNPCFaceDataToActor(rTargetActor, pCacheNPC);
    bNeedsFullUpdate = true;
}

void BGSChargenUtils::PreLoadAllPresetTextures() {
    BSFaceGenManager::QInstance().PreLoadPresetsTextures(spCustomizationData, pTargetNPC, pCharacterPresetsA, uiLastCharacterPreset);
}

void BGSChargenUtils::UnloadAllPresetTextures() {
    BSFaceGenManager::QInstance().UnloadPresetsTextures();
}

void BGSChargenUtils::ForceFullUpdate() {
    rTargetActor.Reset3D(false, 0, true, 0);
}
