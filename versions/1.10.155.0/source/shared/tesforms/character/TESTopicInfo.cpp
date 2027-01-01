#include "bssystem/bstsmartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/character/testopicinfo.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");

void TESTopicInfo::ClearResponseList() {
    m_ListResponses.ClearResponseList();
}

void TESTopicInfo::SetDataInfo(TESTopicInfo *apDataInfo) {
    pDataInfo = apDataInfo;
}

namespace {

TopicResultCallBack::TopicResultCallBack() {}

PADataVisitor::PADataVisitor() {}

bool PAFinder::QFound() const {
    return bFound;
}

}  // namespace
