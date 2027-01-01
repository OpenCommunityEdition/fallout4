#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesnpc.h"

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
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);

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
