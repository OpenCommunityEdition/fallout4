#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/tesrace.local.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/tesobjectweap.h"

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

TESModel *TESRace::GetHeadPartModel(SEX aeSex, unsigned int auiIndex) {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pHeadPartsA && auiIndex < pFaceRelatedData[aeSex]->pHeadPartsA->QSize() && (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex])
        return (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex];
    return 0;
}

BGSTextureSet *TESRace::GetHeadPartTextureSet(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pHeadPartsA && auiIndex < pFaceRelatedData[aeSex]->pHeadPartsA->QSize() && (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex])
        return (*pFaceRelatedData[aeSex]->pHeadPartsA)[auiIndex]->QTextureSet();
    return 0;
}

void TESRace::SetUnarmedWeapon(TESObjectWEAP *apWeapon) {
    pUnarmedWeapon = apWeapon;
}

BGSTextureSet *TESRace::GetFaceDetailsTextureSet(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pFaceDetailsTextureSetsA && auiIndex < pFaceRelatedData[aeSex]->pFaceDetailsTextureSetsA->QSize())
        return (*pFaceRelatedData[aeSex]->pFaceDetailsTextureSetsA)[auiIndex];
    return 0;
}

void TESRace::SetMeatCapTextureSet(BGSTextureSet *apTextureSet) {
    pMeatCapTextureSet = apTextureSet;
}

void TESRace::SetMeatCollarTextureSet(BGSTextureSet *apTextureSet) {
    pMeatCollarTextureSet = apTextureSet;
}

BGSCharacterMorph::Group *TESRace::GetMorphGroup(SEX aeSex, unsigned int auiIndex) const {
    if (pFaceRelatedData[aeSex] && pFaceRelatedData[aeSex]->pMorphGroupsA && auiIndex < pFaceRelatedData[aeSex]->pMorphGroupsA->QSize())
        return (*pFaceRelatedData[aeSex]->pMorphGroupsA)[auiIndex];
    return 0;
}
