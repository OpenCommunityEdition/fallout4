#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/character/testopicinfo.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace { bool FindPlayerAddressData(const BSFixedString &, BSFixedStringCS &, BSFixedString &); }
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale;
extern SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale;
extern SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale;
extern SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale;

SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");

TOPIC_INFO_QUESTSTAGEDATA::TOPIC_INFO_QUESTSTAGEDATA() : usBeginStageID(TESQuestStage::usInvalidStageIndexC),
                                                     usEndStageID(TESQuestStage::usInvalidStageIndexC) {}

TESTopicInfo::TESTopicInfo() {
    TESTopicInfo::InitializeData();
}

void TESTopicInfo::RemoveInfoFromTopic(TESTopic *apTopic) {
    if (apTopic)
        apTopic->RemoveTopicInfo(this);
}

void TESTopicInfo::ClearResponseList() {
    m_ListResponses.ClearResponseList();
}

void TESTopicInfo::GetFormDetailedString(char *apDest, unsigned int auiSize) const {}

bool TESTopicInfo::CheckCondition(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef) {
    bool bResult;
    return CheckCondition(bResult, apActionRef, apTargetRef);
}

void TESTopicInfo::SetDataInfo(TESTopicInfo *apDataInfo) {
    pDataInfo = apDataInfo;
}

namespace {

TopicResultCallBack::TopicResultCallBack() {}

void TopicResultCallBack::operator()() {
    TESObjectREFR::AdvanceDialogueMenu();
}

const BSFixedString &TopicResultCallBack::GetType() const {
    return sCallbackTypeC;
}

}  // namespace

void TESTopicInfo::SetHasPlayerHeardAlready(bool abVal) {
    if (abVal) {
        AddChange(0x40000000);
        m_Data.usFlags |= 0x4000;
    } else {
        RemoveChange(0x40000000);
        m_Data.usFlags &= ~0x4000;
    }
}

void TESTopicInfo::ResetSaidOnceFlags() {
    bSaidOnce = false;
    RemoveChange(-2147483648);
}

void TESTopicInfo::SetInfoIndex(unsigned short iIdx) {
    iInfoIndex = iIdx;
}

void TESTopicInfo::ValidateQuestStage(unsigned short ausStageIndex, const char *asPhaseName) {
    TESQuest *pQuest = pParentTopic ? pParentTopic->GetOwnerQuest() : 0;
    if (ausStageIndex != TESQuestStage::usInvalidStageIndexC && pQuest)
        pQuest->GetHasStage(ausStageIndex);
}

namespace {

PADataVisitor::PADataVisitor() {}

bool PAFinder::QFound() const {
    return bFound;
}

}  // namespace

bool TESTopicInfo::GetPlayerAddressDataForName(const BSFixedString &arPlayerName, BSFixedStringCS &arOutDisplayName,
                                               BSFixedString &arOutFileName) {
    if (!FindPlayerAddressData(arPlayerName, arOutDisplayName, arOutFileName)) {
        if (pPlayer->GetSex() == SEX_MALE) {
            arOutDisplayName << sDefaultPlayerAddressDisplayMale.String();
            arOutFileName << sDefaultPlayerAddressFileMale.String();
        } else {
            arOutDisplayName << sDefaultPlayerAddressDisplayFemale.String();
            arOutFileName << sDefaultPlayerAddressFileFemale.String();
        }
        return false;
    }
    return true;
}
