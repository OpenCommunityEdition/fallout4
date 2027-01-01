#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpc.local.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"

SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
SettingT<GameSettingCollection> TESNPC::fNPCGeneticVariation("fNPCGeneticVariation", 0.5f);
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);

TESNPC::HeadRelatedData::HeadRelatedData(const TESNPC::HeadRelatedData &arThat) : pHairColor(arThat.pHairColor), pFacialHairColor(arThat.pFacialHairColor), pFaceDetails(arThat.pFaceDetails) {}

TESNPC::HeadRelatedData::~HeadRelatedData() {}

TESNPC::HeadRelatedData &TESNPC::HeadRelatedData::operator=(const TESNPC::HeadRelatedData &arThat) {
    pHairColor = arThat.pHairColor;
    pFacialHairColor = arThat.pFacialHairColor;
    pFaceDetails = arThat.pFaceDetails;
    return *this;
}

bool TESNPC::HeadRelatedData::operator==(const TESNPC::HeadRelatedData &arOther) const {
    return pHairColor == arOther.pHairColor && pFacialHairColor == arOther.pFacialHairColor && pFaceDetails == arOther.pFaceDetails;
}

bool TESNPC::IsHeadRelatedDataRequired() const {
    return pHeadRelatedData != 0 && (pHeadRelatedData->pHairColor != 0 || pHeadRelatedData->pFacialHairColor != 0 || pHeadRelatedData->pFaceDetails != 0);
}

namespace {

FindPackageFunctor::FindPackageFunctor(Actor *apActor) : pFound(0), pActor(apActor) {}

}  // namespace

NPC_DATA_PERSIST::NPC_DATA_PERSIST() {}

namespace {

AddNpcsToListFunctor::AddNpcsToListFunctor(bool abCheckFlag, SEX aeSex, BSScrapArray<TESNPC *> &arOutA, TESRace *apRace) : pRace(apRace), eSex(aeSex), bCheckFlag(abCheckFlag), rOutA(arOutA) {}

}  // namespace

namespace NPCAutoCalc {

AVWeightPair::AVWeightPair() : pInfo(0), iWeight(0), pPrev(0), pNext(0) {}

AVWeightPairList::AVWeightPairList() : pHead(0) {}

AVWeightPairPool::AVWeightPairPool() {
    healthPair.pInfo = 0;
    healthPair.iWeight = 0;
    healthPair.pPrev = 0;
    healthPair.pNext = 0;
    actionPointsPair.pInfo = 0;
    actionPointsPair.iWeight = 0;
    actionPointsPair.pPrev = 0;
    actionPointsPair.pNext = 0;
    staminaPair.pInfo = 0;
    staminaPair.iWeight = 0;
    staminaPair.pPrev = 0;
    staminaPair.pNext = 0;
}

ThreadLocalStorage::ThreadLocalStorage() : pNext(0) {
    Pool.healthPair.pInfo = 0;
    Pool.healthPair.iWeight = 0;
    Pool.healthPair.pPrev = 0;
    Pool.healthPair.pNext = 0;
    Pool.actionPointsPair.pInfo = 0;
    Pool.actionPointsPair.iWeight = 0;
    Pool.actionPointsPair.pPrev = 0;
    Pool.actionPointsPair.pNext = 0;
    Pool.staminaPair.pInfo = 0;
    Pool.staminaPair.iWeight = 0;
    Pool.staminaPair.pPrev = 0;
    Pool.staminaPair.pNext = 0;
}

}  // namespace NPCAutoCalc

SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);

namespace {

RemovePartsFromList::RemovePartsFromList(BSScrapArray<BGSHeadPart *> *apScrap) : pScrap(apScrap), bHeadPartsChanged(false) {}

bool RemovePartsFromList::QPartsChanged() const {
    return bHeadPartsChanged;
}

SettingT<GameSettingCollection> sPronounMale("sPronounMale", "he");
SettingT<GameSettingCollection> sPronounFemale("sPronounFemale", "she");
SettingT<GameSettingCollection> sPronounObjMale("sPronounObjMale", "him");
SettingT<GameSettingCollection> sPronounObjFemale("sPronounObjFemale", "her");
SettingT<GameSettingCollection> sPronounPosMale("sPronounPosMale", "his");
SettingT<GameSettingCollection> sPronounPosFemale("sPronounPosFemale", "hers");
SettingT<GameSettingCollection> sPronounPosObjMale("sPronounPosObjMale", "his");
SettingT<GameSettingCollection> sPronounPosObjFemale("sPronounPosObjFemale", "her");
SettingT<GameSettingCollection> sPronounRefMale("sPronounRefMale", "himself");
SettingT<GameSettingCollection> sPronounRefFemale("sPronounRefFemale", "herself");
SettingT<GameSettingCollection> sPronounIntMale("sPronounIntMale", "himself");
SettingT<GameSettingCollection> sPronounIntFemale("sPronounIntFemale", "herself");
SettingT<GameSettingCollection> sGenderMale("sGenderMale", "male");
SettingT<GameSettingCollection> sGenderFemale("sGenderFemale", "female");

}  // namespace

FindAssociationType::FindAssociationType(BGSAssociationType *apType) : pSearchType(apType), bFound(false) {}

BSContainer::ForEachResult FindAssociationType::operator()(const BGSRelationship *apRel) {
    if (apRel && apRel->QAssociationType() == pSearchType) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

FindFamilyType::FindFamilyType() : bFound(false) {}

BSContainer::ForEachResult FindFamilyType::operator()(const BGSRelationship *apRel) {
    if (apRel && apRel->QAssociationType() && apRel->QAssociationType()->QFamilyAssociation()) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

FindMinMaxRelationships::FindMinMaxRelationships() : pBest(0), iBest(-2147483648), pWorst(0), iWorst(0x7FFFFFFF) {}

MakeFriendanEnemyofPlayerfunctor::MakeFriendanEnemyofPlayerfunctor() {}
