#include "bscore/bsassert.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bscore/bsstringutilities.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/tesresponse.h"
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

namespace {

BSReadWriteLock InfoMapLock;

}  // namespace

TOPIC_INFO_QUESTSTAGEDATA::TOPIC_INFO_QUESTSTAGEDATA()
    : usBeginStageID(TESQuestStage::usInvalidStageIndexC), usEndStageID(TESQuestStage::usInvalidStageIndexC) {
}

void ResponseListWrapper::ClearResponseList() {
    TESResponse *pres = pHead;
    if (pres) {
        TESResponse *pnext;
        do {
            pnext = pres->QNext();
            delete pres;
            pres = pnext;
        } while (pnext);
        pHead = pnext;
        return;
    }
    pHead = 0;
}

void ResponseListWrapper::CopyResponseList(TESResponse *apHead) {
    ClearResponseList();

    TESResponse *pprev = nullptr;
    while (apHead) {
        AutoMemContext tempMemContext(MC_GAME_MISC, true, "..\\Shared\\TESForms\\Character\\TESTopicInfo.cpp", 507);
        TESResponse *pnewResponse = new TESResponse;
        pnewResponse->Copy(apHead);
        if (pprev)
            pprev->SetNext(pnewResponse);
        else
            AddTail(pnewResponse);
        pprev = pnewResponse;
        apHead = apHead->QNext();
    }
}

void ResponseListWrapper::InsertBefore(TESResponse *apLocation, TESResponse *apItem) {
    if (apLocation == pHead) {
        apItem->SetNext(pHead);
        pHead = apItem;
    } else {
        TESResponse *pprev = pHead;
        while (pprev) {
            TESResponse *pcurr = pprev->QNext();
            if (pcurr == apLocation) {
                pprev->SetNext(apItem);
                apItem->SetNext(pcurr);
                break;
            }
            pprev = pcurr;
        }
    }
}

void ResponseListWrapper::InsertAfter(TESResponse *apLocation, TESResponse *apItem) {
    TESResponse *pnext = apLocation->QNext();
    apLocation->SetNext(apItem);
    apItem->SetNext(pnext);
}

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

bool TESTopicInfo::BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly) {
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString) {
        TESTopic *pparenttopic = GetOwnerTopic();
        if (pparenttopic) {
            if (abAllowParentGroups)
                bretval = pparenttopic->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!bretval && apGroupFORM->iFormID == 7 && pparenttopic->FormIDMatchesWithoutIndex(apGroupFORM->flags))
                bretval = true;
        }
    }
    return bretval;
}

void TESTopicInfo::GetFormDetailedString(char *apDest, unsigned int auiSize) const {}

void TESTopicInfo::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    unsigned int saidChange = 0x80000000;
    int flagsChange = 0x40000000;
    if (apLoadGameBuffer->GetChangeFlags().CheckFlags(saidChange))
        bSaidOnce = true;
    if (apLoadGameBuffer->GetChangeFlags().CheckFlags(0x40000000)) {
        AddChange(flagsChange);
        m_Data.usFlags |= 0x4000;
    }
}

void TESTopicInfo::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x80000000))
        bSaidOnce = false;
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x40000000)) {
        RemoveChange(0x40000000);
        m_Data.usFlags &= 0xBFFF;
    }
}

bool TESTopicInfo::CheckCondition(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef) {
    bool bResult;
    return CheckCondition(bResult, apActionRef, apTargetRef);
}

void TESTopicInfo::SetDataInfo(TESTopicInfo *apDataInfo) {
    pDataInfo = apDataInfo;
}

void TESTopicInfo::CloneResponseList(ResponseListWrapper &aResponseListWrapper) {
    TESTopicInfo *pTopicInfo = pDataInfo;
    if (pTopicInfo) {
        pTopicInfo->GetResponseList(&aResponseListWrapper);
        return;
    }
    if (&aResponseListWrapper) {
        TESResponse *pResponse = m_ListResponses.QResponseList();
        aResponseListWrapper.CopyResponseList(pResponse);
    }
}

namespace {

TopicResultCallBack::TopicResultCallBack() {}

void TopicResultCallBack::operator()() {
    TESObjectREFR::AdvanceDialogueMenu();
}

const BSFixedString &TopicResultCallBack::GetType() const {
    return sCallbackTypeC;
}

const BSFixedString TopicResultCallBack::sCallbackTypeC("TopicInfo");

}  // namespace

BGSScene *TESTopicInfo::StartSceneOnEnd(BSPointerHandle<TESObjectREFR> ahRef) {
    BGSScene *pstartscene = 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
    if (spref) {
        if (QStartSceneOnEnd()) {
            pstartscene = GetScene();
            StartScene(spref);
        }
    }
    return pstartscene;
}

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

void TESTopicInfo::GetInfoDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol> &aString, bool abFirstOnly) {
    aString.Set(0, 0);
    ResponseListWrapper *presplist = pDataInfo ? pDataInfo->GetResponseList(0) : &m_ListResponses;
    if (pDataInfo) {
        TESTopicInfo *shared = pDataInfo;
        presplist = shared->pDataInfo ? shared->pDataInfo->GetResponseList(0) : &shared->m_ListResponses;
        aString += "<<Shared>> ";
    }
    for (TESResponse *plist = presplist->QResponseList(); plist; plist = plist->QNext()) {
        aString += plist->GetResponseText();
        if (plist->QNext())
            aString += " | ";
        if (abFirstOnly)
            break;
    }
}

void TESTopicInfo::ValidateQuestStage(unsigned short ausStageIndex, const char *asPhaseName) {
    TESQuest *pparentQuest = pParentTopic ? pParentTopic->GetOwnerQuest() : nullptr;
    if (ausStageIndex != TESQuestStage::usInvalidStageIndexC) {
        if (pparentQuest) {
            if (!pparentQuest->GetHasStage(ausStageIndex)) {
                BSWARNING(WARN_MASTERFILE,
                          "Topic info (%08X) cannot set quest stage %u on %s because the parent quest %s (%08X) doesn't have a stage with "
                          "that index.",
                          GetFormID(), ausStageIndex, asPhaseName, pparentQuest->GetFormEditorID(), pparentQuest->GetFormID());
            }
        } else {
            BSWARNING(WARN_MASTERFILE, "Topic info (%08X) cannot set a quest stage on %s because it has no parent quest.", GetFormID(),
                      asPhaseName);
        }
    }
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
