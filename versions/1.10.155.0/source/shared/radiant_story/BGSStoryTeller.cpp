#include "bsmain/xinisetting.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/radiant_story/bgsstoryteller.local.h"

namespace {

SettingT<INISettingCollection> fStoryTellerQuestFindTime("fStoryTellerQuestFindTime:General", 2.0f);

RunQuestsFunctor::RunQuestsFunctor(BGSStoryTeller *apStoryTeller) : pStoryTeller(apStoryTeller) {}

}  // namespace
