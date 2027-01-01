#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/package.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/bgsoverridepackcollection.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/formulas/aiformulas.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpc.local.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { extern BGSDefaultObject FemaleKeyword; }
extern NiPoint3 kDefaultMorphWeight;
extern FORM_ENUM_STRING formEnumString[159];
extern NiPointer<PlayerCharacter> pPlayer;

namespace {

void ModKeywords(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    BGSKeywordForm::ModKeywords(arData, arMod, apObj, acRank);
}

void ModEnchantments(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    EnchantmentItem::ModEnchantments(arData, arMod, apObj, acRank);
}

void ModMaterialSwaps(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    BGSMaterialSwap::ModMaterialSwaps(arData, arMod, apObj, acRank);
}

}  // namespace

bool GetsXPOffset(const TESNPC::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    short sXPOffset = arData.sXPOffset;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = sXPOffset;
    return true;
}

bool GetfColorRemappingIndex(const TESNPC::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fColorRemappingIndex = arData.fColorRemappingIndex;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fColorRemappingIndex;
    return true;
}

namespace NPCUtils {

const BGSKeyword *GetFemaleKeyword() {
    if (FemaleKeyword.QForm() && FemaleKeyword.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<const BGSKeyword *>(FemaleKeyword.QForm());
    return 0;
}

}  // namespace NPCUtils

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

TESNPC::HeadRelatedData::HeadRelatedData() : pHairColor(0), pFacialHairColor(0), pFaceDetails(0) {}

TESNPC::HeadRelatedData::HeadRelatedData(const TESNPC::HeadRelatedData &arThat) : pHairColor(arThat.pHairColor),
                                         pFacialHairColor(arThat.pFacialHairColor), pFaceDetails(arThat.pFaceDetails) {}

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
    return pHeadRelatedData != 0 && (pHeadRelatedData->pHairColor != 0 || pHeadRelatedData->pFacialHairColor != 0 ||
        pHeadRelatedData->pFaceDetails != 0);
}

void TESNPC::CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart *> &arHeadParts, BGSHeadPart **&apToHeadPartsA,
                               unsigned int &auiToNumHeadParts) {
    if (arHeadParts.QSize() != 0)
        CopyHeadPartsFrom(reinterpret_cast<BGSHeadPart *const *>(&arHeadParts[0]), arHeadParts.QSize(), apToHeadPartsA, auiToNumHeadParts);
}

const char *TESNPC::GetShortName() const {
    const char *pString = ShortName.QString();
    if (pString && *pString != 0)
        return pString;
    return GetFullName();
}

const char *TESNPC::GetModel(bool abChargen) const {
    if (GetFormRace())
        return GetFormRace()->GetModel(GetSex(), abChargen);
    return "";
}

bool TESNPC::GetRootBehaviorGraphName(BSFixedString &arOutFileName) const {
    return GetFormRace() && GetRootBehaviorGraphName(*GetFormRace(), GetSex(), arOutFileName, false);
}

namespace {

FindPackageFunctor::FindPackageFunctor(Actor *apActor) : pFound(0), pActor(apActor) {}

BSContainer::ForEachResult FindPackageFunctor::operator()(TESForm *apForm) {
    if (apForm && static_cast<TESPackage *>(apForm)->QualifyAsCurrentPackage(pActor)) {
        pFound = static_cast<TESPackage *>(apForm);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

void TESNPC::SetClass(TESClass *apClass) {
    pCl = apClass;
    AddChange(1024);
}

NPC_DATA_PERSIST::NPC_DATA_PERSIST() {}

namespace {

AddNpcsToListFunctor::AddNpcsToListFunctor(bool abCheckFlag, SEX aeSex, BSScrapArray<TESNPC *> &arOutA, TESRace *apRace) : pRace(apRace),
                                           eSex(aeSex), bCheckFlag(abCheckFlag), rOutA(arOutA) {}

}  // namespace

float TESNPC::GetSexFaceOffset() {
    if (GetSex() == SEX_MALE)
        return -2.0f;
    return 2.0f;
}

void TESNPC::InitValues(bool abPC) {
    if (GetFormRace() && pCl) {
        if (IsAutoCalc())
            AutoCalcSkillsAttributes();
        AddChange(520);
    }
}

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

TESNPC *TESNPC::GetDefaultNPC() {
    if (!pDefaultNPC) {
        TESNPC *pNPC = new TESNPC;
        pDefaultNPC = pNPC;
        pNPC->SetTemporary();
        pDefaultNPC->SetFormRace(static_cast<TESRace *>(TESDataHandler::QInstance().GetFormOfTypeAtIndex(17, 0)));
        TESForm *pFormOfTypeAtIndex = TESDataHandler::QInstance().GetFormOfTypeAtIndex(13, 0);
        TESNPC *pDefaultNP = pDefaultNPC;
        pDefaultNP->pCl = static_cast<TESClass *>(pFormOfTypeAtIndex);
        pDefaultNP->AddChange(1024);
    }
    return pDefaultNPC;
}

void TESNPC::FreeDefaultNPC() {
    if (pDefaultNPC) {
        delete pDefaultNPC;
        pDefaultNPC = 0;
    }
}

void TESNPC::UnClone3D(TESObjectREFR *apRequester) {
    TESObject::UnClone3D(apRequester);
}

void TESNPC::SetActorValue(const ActorValueInfo &arInfo, float afValue) {
    SetBaseActorValue(arInfo, afValue);
    if (arInfo.QType() != ActorValue::DERIVED_ATTRIBUTE)
        AddChange(512);
}

TESCombatStyle *TESNPC::GetCombatStyle() {
    return pCombatStyle;
}

void TESNPC::SetCombatStyle(TESCombatStyle *apCombatStyle) {
    pCombatStyle = apCombatStyle;
}

namespace {

RemovePartsFromList::RemovePartsFromList(BSScrapArray<BGSHeadPart *> *apScrap) : pScrap(apScrap), bHeadPartsChanged(false) {}

bool RemovePartsFromList::QPartsChanged() const {
    return bHeadPartsChanged;
}

}  // namespace

bool TESNPC::FindInFileFast(TESFile *apFile) {
    return apFile && iFileOffset != 0 && apFile->OpenTES(NiFile::READ_ONLY, false) && apFile->SetOffset(iFileOffset) &&
        apFile->GetTESForm() == formEnumString[45].cFormID && apFile->GetFormData()->iFormID == GetFormID();
}

void TESNPC::ApplyWeightFaceMorph(BSFaceGenNiNode *apFaceGenNiNode) const {}

void TESNPC::ApplyWeightFaceMorph(BSTriShape *apTriShape) const {}

int TESNPC::GetSoundLevelValue() {
    return AiFormulas::GetSoundLevelValue(static_cast<SOUND_LEVEL>(ucSoundLevel), 1.0f);
}

namespace {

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

BSContainer::ForEachResult FindMinMaxRelationships::operator()(const BGSRelationship *apRel) {
    if (apRel) {
        int iRelationshipValue = BGSRelationship::GetRelationshipValue(apRel->GetRelationshipLevel());
        if (iRelationshipValue > iBest) {
            iBest = iRelationshipValue;
            pBest = apRel;
        }
        if (iRelationshipValue < iWorst) {
            iWorst = iRelationshipValue;
            pWorst = apRel;
        }
    }
    return BSContainer::Continue;
}

MakeFriendanEnemyofPlayerfunctor::MakeFriendanEnemyofPlayerfunctor() {}

BSContainer::ForEachResult MakeFriendanEnemyofPlayerfunctor::operator()(const BGSRelationship *apRel) {
    if (apRel && apRel->GetRelationshipLevel() <= BGSRelationship::FRIEND)
        BGSRelationship::SetRelationshipLevel(apRel->QNPC2(), pPlayer->GetNPC(), BGSRelationship::FOE);
    return BSContainer::Continue;
}

TESPackage *TESNPC::ComputeFollowerCommandPackage(Actor *apActor) {
    return ComputePackage(apActor, pFollowerCommandPackList);
}

TESPackage *TESNPC::ComputePlayerOnElevatorOverridePackage(Actor *apActor) {
    return ComputePackage(apActor, pElevatorOverRidePackList);
}

void TESNPC::SetDefaultOutfit(BGSOutfit *apOutfit) {
    pDefOutfit = apOutfit;
    AddChange(0x1000);
}

void TESNPC::SetSleepOutfit(BGSOutfit *apOutfit) {
    pSleepOutfit = apOutfit;
    AddChange(0x2000);
}

const NiPoint3 &TESNPC::QDefaultMorphWeight() {
    return kDefaultMorphWeight;
}

void TESNPC::SetMorphWeight(const NiPoint3 &arkWeight) {
    MorphWeight = arkWeight;
}

float TESNPC::GetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION arcBoneName) const {
    if (pMorphRegionSliderValuesA && arcBoneName != BGSCharacterMorph::BMR_COUNT)
        return (*pMorphRegionSliderValuesA)[arcBoneName];
    return 0.0f;
}

BGSKeywordForm *TESNPC::InstanceData::GetKeywordData() const {
    return pKeywords;
}

void TESNPC::InstanceData::DeleteKeywordData() {
    delete pKeywords;
    pKeywords = 0;
}

BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *TESNPC::InstanceData::GetEnchantmentArray() const {
    return pEnchantments;
}

BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *TESNPC::InstanceData::GetMaterialSwapArray() const {
    return pMaterialSwapA;
}

float TESNPC::InstanceData::GetColorRemappingIndex() const {
    return fColorRemappingIndex;
}
