#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"

SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);

TESTopic::InfoTree::Node::Node() : usLeft(0xFFFF), usRight(0xFFFF) {}

TESTopic::InfoTree::Node::Node(const TESTopic::InfoTree::Node &arRhs) : usLeft(arRhs.usLeft), usRight(arRhs.usRight) {}

TESTopic::InfoTree::Node::~Node() {}

void TESTopic::InfoTree::Node::SetLeft(unsigned short ausLeft) {
    usLeft = ausLeft;
}

void TESTopic::InfoTree::Node::SetRight(unsigned short ausRight) {
    usRight = ausRight;
}

TESTopic::InfoTree::~InfoTree() {}

SettingT<GameSettingCollection> sTestTopicSetting("sTestTopicSetting", "");

namespace {

SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMr("sDefaultPlayerAddressDisplayMr", "Mister");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMr("sDefaultPlayerAddressFileMr", "Mister");
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMiss("sDefaultPlayerAddressDisplayMiss", "Miss");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMiss("sDefaultPlayerAddressFileMiss", "Miss");

}  // namespace

TESTopicInfo *TESTopic::CreateInfoAtIndex(int aiIndex) {
    return 0;
}

TESTopicInfo *TESTopic::GetInfoByIndex(unsigned int auiInfoIndex) const {
    if (auiInfoIndex < uiNumTopicInfos)
        return pTopicInfosA[auiInfoIndex];
    return 0;
}

void TESTopic::AlterOwner(TESTopicInfo *pInfo) {
    if (pInfo->pParentTopic)
        pInfo->pParentTopic->SetAltered(true);
}

void TESTopic::ResetAllTopics() {}

void TESTopic::SetOwnerBranch(BGSDialogueBranch *apBranch) {
    pOwnerBranch = apBranch;
    if (apBranch && !apBranch->QStartingTopic())
        apBranch->SetStartingTopic(this);
}
