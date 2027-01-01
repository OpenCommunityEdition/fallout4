#include <windows.h>
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/character/testopicinfo.h"

extern DIALOGUE_SUBTYPE_DATA pTopicSubtypeData[125];

SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);

TESTopic::InfoTree::Node::Node() : usLeft(0xFFFF), usRight(0xFFFF) {}

TESTopic::InfoTree::Node::Node(const TESTopic::InfoTree::Node &arRhs) : usLeft(arRhs.usLeft), usRight(arRhs.usRight) {}

TESTopic::InfoTree::Node::~Node() {}

unsigned short TESTopic::InfoTree::Node::QLeft() const {
    return usLeft;
}

unsigned short TESTopic::InfoTree::Node::QRight() const {
    return usRight;
}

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

const char *TESTopic::GetFormEditorID() const {
    if (cFormEditorID.QString())
        return cFormEditorID.QString();
    return "";
}

TESTopicInfo *TESTopic::CreateInfoAtIndex(int aiIndex) {
    return 0;
}

void TESTopic::ClearSaidOnceInfos() {
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i) {
        if (pTopicInfosA[i] && pTopicInfosA[i]->IsSayOnce() && pTopicInfosA[i]->SaidOnce())
            pTopicInfosA[i]->ResetSaidOnceFlags();
    }
}

TESTopicInfo *TESTopic::GetInfoByIndex(unsigned int auiInfoIndex) const {
    if (auiInfoIndex < uiNumTopicInfos)
        return pTopicInfosA[auiInfoIndex];
    return 0;
}

void TESTopic::ResetInfoIndexes() {
    for (unsigned short i = 0; i < uiNumTopicInfos; ++i) {
        if (pTopicInfosA[i])
            pTopicInfosA[i]->SetInfoIndex(i);
    }
}

void TESTopic::AlterOwner(TESTopicInfo *pInfo) {
    if (pInfo->pParentTopic)
        pInfo->pParentTopic->SetAltered(true);
}

namespace {

int QuickSortTopicCompare(TESForm *apForm1, TESForm *apForm2) {
    return _stricmp(apForm1->GetFormEditorID(), apForm2->GetFormEditorID());
}

}  // namespace

void TESTopic::ResetChallengeInfos() {
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i) {
        TESTopicInfo *pTopicInfo = pTopicInfosA[i];
        if (pTopicInfo) {
            pTopicInfo->SetSuccessLevel(CC_SUCCESS_NONE);
            pTopicInfo->SetHasPlayerHeardAlready(false);
        }
    }
}

void TESTopic::ResetAllTopics() {}

void TESTopic::ResetTopics() {
    m_uiPriorityAndJournalIndex &= ~0xFFFFFF;
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i)
        pTopicInfosA[i]->SetAltered(false);
}

bool TESTopic::IsParentForm() {
    return true;
}

bool TESTopic::IsFormTypeChild(unsigned char aeType) {
    return aeType == 79;
}

bool TESTopic::IsFormTypeDialogueChild(unsigned char aeType) {
    return aeType == 79;
}

void TESTopic::SetOwnerBranch(BGSDialogueBranch *apBranch) {
    pOwnerBranch = apBranch;
    if (apBranch && !apBranch->QStartingTopic())
        apBranch->SetStartingTopic(this);
}

void TESTopic::KillSDM() {
    for (unsigned int i = 0; i < 125; ++i) {
        BSFixedString *pDefaultTopicTextSettingString = pTopicSubtypeData[i].pDefaultTopicTextSettingString;
        delete pDefaultTopicTextSettingString;
    }
}
