#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/dialogue/dialogueitem.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/xgamesetting.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\TESTopic.cpp"
extern DIALOGUE_SUBTYPE_DATA pTopicSubtypeData[125];

SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);

TESTopic::InfoTree::Node::Node() : usLeft(0xFFFF), usRight(0xFFFF) {}

TESTopic::InfoTree::Node::Node(const TESTopic::InfoTree::Node &arRhs) : usLeft(arRhs.usLeft), usRight(arRhs.usRight) {}

TESTopic::InfoTree::Node::~Node() {}

TESTopic::InfoTree::Node TESTopic::InfoTree::Node::operator=(TESTopic::InfoTree::Node arRhs) {
    usLeft = arRhs.usLeft;
    usRight = arRhs.usRight;
    return *this;
}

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

void *TESTopic::InfoTree::operator new(unsigned __int64 auiSize, unsigned int auiNodeCount) {
    return ourMalloc(auiSize + static_cast<unsigned __int64>(auiNodeCount) * 4);
}

void TESTopic::InfoTree::operator delete(void *apMem) {
    ourFree(apMem);
}

unsigned short TESTopic::InfoTree::QFirstRoot() const {
    return Roots.QRight();
}

SettingT<GameSettingCollection> sTestTopicSetting("sTestTopicSetting", "");

namespace {

SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMr("sDefaultPlayerAddressDisplayMr", "Mister");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMr("sDefaultPlayerAddressFileMr", "Mister");
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMiss("sDefaultPlayerAddressDisplayMiss", "Miss");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMiss("sDefaultPlayerAddressFileMiss", "Miss");

}  // namespace

#ifndef BETAVERSION
const char *TESTopic::GetFormEditorID() const {
    if (cFormEditorID.QString())
        return cFormEditorID.QString();
    return "";
}
#endif

void TESTopic::Compact(bool abForceReallocate) {
    unsigned int uicurrGap = 0xFFFFFFFF;
    unsigned int uiactiveInfoCount = 0;
    unsigned int ui = 0;
    for (; ui < uiNumTopicInfos && uicurrGap == 0xFFFFFFFF; ++ui) {
        if (!pTopicInfosA[ui])
            uicurrGap = ui;
        else
            ++uiactiveInfoCount;
    }

    if (uicurrGap != 0xFFFFFFFF) {
        for (ui = uicurrGap + 1; ui < uiNumTopicInfos; ++ui) {
            if (pTopicInfosA[ui]) {
                pTopicInfosA[uicurrGap] = pTopicInfosA[ui];
                ++uicurrGap;
                ++uiactiveInfoCount;
            }
        }
        BSASSERT(708, uiactiveInfoCount < uiNumTopicInfos, "TESTopic compaction failure.");
        abForceReallocate |= uiactiveInfoCount <= uiTopicInfoAllocSize / 2;
        uiNumTopicInfos = uiactiveInfoCount;
    }

    if (abForceReallocate && uiactiveInfoCount < uiTopicInfoAllocSize) {
        uiTopicInfoAllocSize = uiactiveInfoCount;
        TESTopicInfo **pnewInfoA = nullptr;
        if (uiactiveInfoCount) {
            pnewInfoA = new TESTopicInfo *[uiactiveInfoCount];
            for (ui = 0; ui < uiactiveInfoCount; ++ui)
                pnewInfoA[ui] = pTopicInfosA[ui];
        }
        delete[] pTopicInfosA;
        pTopicInfosA = pnewInfoA;
    }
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

TESTopicInfo *TESTopic::GetInfoByID(unsigned int aiInfoID, bool abReverse) {
    TESTopicInfo *presult = 0;
    if (abReverse && uiNumTopicInfos) {
        for (unsigned int i = uiNumTopicInfos; i; --i) {
            TESTopicInfo *pInfo = pTopicInfosA[i - 1];
            if (pInfo && pInfo->GetFormID() == aiInfoID) {
                presult = pInfo;
                i = 1;
            }
        }
    } else {
        for (unsigned int j = 0; j < uiNumTopicInfos; ++j) {
            TESTopicInfo *info = j >= uiNumTopicInfos ? 0 : pTopicInfosA[j];
            if (info && info->GetFormID() == aiInfoID) {
                presult = info;
                j = uiNumTopicInfos;
            }
        }
    }
    return presult;
}

TESTopicInfo *TESTopic::GetInfoByIndex(unsigned int auiInfoIndex) const {
    if (auiInfoIndex < uiNumTopicInfos)
        return pTopicInfosA[auiInfoIndex];
    return 0;
}

unsigned int TESTopic::GetValidInfoCount() const {
    unsigned int uibadInfos = 0;
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i) {
        if (!pTopicInfosA[i] || pTopicInfosA[i]->GetDelete())
            ++uibadInfos;
    }
    return uiNumTopicInfos - uibadInfos;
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

TESTopicInfo *TESTopic::GetMatchingInfo(bool &abDispositionFailure, TESObjectREFR *apSpeaker, TESObjectREFR *apTarget) const {
    return GetMatchingInfo(abDispositionFailure, apSpeaker, apTarget, false, 0, 0, 0);
}

TESTopicInfo *TESTopic::GetMatchingInfo(const TESTopic *abDispositionFailure, bool &apSpeaker, TESObjectREFR *apTarget,
                                        TESObjectREFR *abIsConversation, bool apPreviousTopic, TESTopic *apConversationList,
                                        BSSimpleList<DialogueItem *> *apAllowedInfoGroup) {
    if (abDispositionFailure)
        return abDispositionFailure->GetMatchingInfo(apSpeaker, apTarget, abIsConversation, apPreviousTopic, apConversationList,
            apAllowedInfoGroup, 0);
    return 0;
}

CHARISMA_CHALLENGE_SUCCESS TESTopic::GetTopicChallangeSuccess() {
    CHARISMA_CHALLENGE_SUCCESS esuccess = CC_SUCCESS_NONE;
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i) {
        if (!esuccess)
            break;
        TESTopicInfo *pinfo = pTopicInfosA[i];
        if (pinfo && (esuccess == CC_SUCCESS_NONE || pinfo->GetSuccessLevel() != CC_SUCCESS_NONE))
            esuccess = pinfo->GetSuccessLevel();
    }
    return esuccess;
}

void TESTopic::ResetChallengeInfos() {
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i) {
        TESTopicInfo *pTopicInfo = pTopicInfosA[i];
        if (pTopicInfo) {
            pTopicInfo->SetSuccessLevel(CC_SUCCESS_NONE);
            pTopicInfo->SetHasPlayerHeardAlready(false);
        }
    }
}

bool TESTopic::GetAllMatchingInfos(BSTArray<TESTopicInfo *> *apAddToArray, bool &abDispositionFailure, TESObjectREFR *apSpeaker,
    TESObjectREFR *apTarget, bool abIsConversation, TESTopic *apPreviousTopic) const {
    AutoMemContext tempMemContext(MC_GAME_QUESTS, true, BS_FILE, 1699);
    abDispositionFailure = false;
    bool bresult = false;
    if (!CheckFormFlags(0x20) && pInfoTree) {
        TESQuest *pquest = GetOwnerQuest();
        ConditionCheckParams conditionParams(apSpeaker, apTarget, pquest);
        if (apSpeaker->QIsPlayer() || pquest->QConditions()->IsTrue(conditionParams))
            bresult = GetAllMatchingInfosHelper(apAddToArray, abDispositionFailure, apSpeaker, apTarget, abIsConversation,
                apPreviousTopic, 0);
    }
    return bresult;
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

void TESTopic::RemoveTopicInfo(TESTopicInfo *apInfo) {
    unsigned int i = 0;
    bool bfound = false;
    unsigned int j = i;
    unsigned int n = uiNumTopicInfos;
    if (n) {
        do {
            if (pTopicInfosA[j] == apInfo) {
                pTopicInfosA[j] = 0;
                n = uiNumTopicInfos;
                bfound = true;
                j = n;
            }
            ++j;
        } while (j < n);
        if (bfound) {
            Compact(false);
            if (uiNumTopicInfos > i) {
                unsigned short k = 0;
                do {
                    if (pTopicInfosA[k])
                        pTopicInfosA[k]->SetInfoIndex(k);
                    ++k;
                } while (k < uiNumTopicInfos);
            }
        }
    }
}

void TESTopic::InsertTopicInfosAt(unsigned int auiIndex, BSScrapArray<TESTopicInfo *> &arInsertA) {
    if (arInsertA.QSize()) {
        if (uiNumTopicInfos + arInsertA.QSize() > uiTopicInfoAllocSize) {
            uiTopicInfoAllocSize = BSMAX(uiTopicInfoAllocSize * 2, uiNumTopicInfos + arInsertA.QSize());
            TESTopicInfo **pnewtopicInfosA = new TESTopicInfo *[uiTopicInfoAllocSize];
            for (unsigned int i = 0; i < auiIndex; ++i)
                pnewtopicInfosA[i] = pTopicInfosA[i];
            for (unsigned int i = 0; i < arInsertA.QSize(); ++i)
                pnewtopicInfosA[auiIndex + i] = arInsertA[i];
            for (unsigned int i = auiIndex; i < uiNumTopicInfos; ++i)
                pnewtopicInfosA[arInsertA.QSize() + i] = pTopicInfosA[i];
            delete[] pTopicInfosA;
            pTopicInfosA = pnewtopicInfosA;
        } else {
            unsigned int j = uiNumTopicInfos + arInsertA.QSize() - 1;
            for (unsigned int i = uiNumTopicInfos; i > auiIndex; --i, --j)
                pTopicInfosA[j] = pTopicInfosA[i - 1];
            for (unsigned int i = 0; i < arInsertA.QSize(); ++i)
                pTopicInfosA[auiIndex + i] = arInsertA[i];
        }
        uiNumTopicInfos += arInsertA.QSize();
    }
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

unsigned int TESTopic::GetFullNameLength() const {
    unsigned int uiLength = GetFullNameString().QLength();
    if (uiLength == 0)
        return static_cast<unsigned int>(strlen(pTopicSubtypeData[m_Data.iSubtype].pDefaultTopicTextSetting->String()));
    return uiLength;
}

const char *TESTopic::GetFullName() const {
    if (GetFullNameString().QString() && *GetFullNameString().QString() != 0)
        return GetFullNameString().QString();
    return pTopicSubtypeData[m_Data.iSubtype].pDefaultTopicTextSetting->String();
}

bool TESTopic::IsExclusiveOrBlockingTopic() const {
    return pOwnerBranch && (pOwnerBranch->QFlagIsSet(BGSDialogueBranch::Blocking) || pOwnerBranch->QFlagIsSet(BGSDialogueBranch::Exclusive));
}

bool TESTopic::BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly) {
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString) {
        TESQuest *powner = GetOwnerQuest();
        if (powner) {
            if (abAllowParentGroups)
                bretval = powner->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!bretval) {
                if (apGroupFORM->iFormID == 10 && powner->FormIDMatchesWithoutIndex(apGroupFORM->flags)) {
                    bretval = true;
                } else if (!apGroupFORM->iFormID && apGroupFORM->flags == formEnumString[78].iFormString)
                    bretval = true;
            }
        }
    }
    return bretval;
}

void TESTopic::CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup) {
    if (apOutGroupFORM) {
        apOutGroupFORM->form = 0;
        if (apParentGroup) {
            TESQuest *powner = GetOwnerQuest();
            if (powner && !apParentGroup->GroupData.iFormID && apParentGroup->GroupData.flags == formEnumString[80].iFormString) {
                apOutGroupFORM->form = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 10;
                apOutGroupFORM->flags = powner->GetFormID();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
        }
    }
}
