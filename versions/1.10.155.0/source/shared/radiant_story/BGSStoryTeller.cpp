#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsjobs.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/radiant_story/bgsstorymanager.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/radiant_story/bgsstoryteller.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace { extern bool bUseTimedFind; }

namespace {

SettingT<INISettingCollection> fStoryTellerQuestFindTime("fStoryTellerQuestFindTime:General", 2.0f);
BSSpinLock QuestArrayLock;
BSSpinLock FindQuestLock;

#ifdef BETAVERSION
SettingT<INISettingCollection> bShowStartUpQuestTiming("bShowStartUpQuestTiming:General", false);
#endif

}  // namespace

BSEventNotifyControl BGSStoryTeller::ProcessEvent(const TESQuestStageItemDoneEvent &arQuestStageItemDoneEvent,
                                                  BSTEventSource<TESQuestStageItemDoneEvent> *apTEventSource) {
    RemoveWaitingStageForQuest(arQuestStageItemDoneEvent.uiQuestFormID, arQuestStageItemDoneEvent.usStageID,
        arQuestStageItemDoneEvent.ucItemID);
    return Continue;
}

void BGSStoryTeller::FindQuestsForAllEventsInQueue() {
    if (ImmediateEventsA.QSize() != 0 || StoryEventQueueA.QSize() != 0) {
        BGSStoryManager::QInstance().Revert();
        TESQuest::ClearPartialQuestData();
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().ProcessEvents();
        bUseTimedFind = false;
        FindQuestsForEvents();
        bUseTimedFind = true;
    }
}

void BGSStoryTeller::FindQuestsForEventsAndUpdate(BSJobs::JobList *apJobList) {
    FindQuestsForEvents();
    UpdateRunningQuests(apJobList);
}

void BGSStoryTeller::HandleGoDormant(TESQuest &arQuest) {
    if (arQuest.IsSafeToFreeInfos())
        arQuest.FreeAllChildData(false);
    else
        InfoClearQuestsA.Add(&arQuest);
}

namespace {

void BeginStartUpQuest(bool abShowStartUpQuestTiming, BGSStoryTeller *apStoryTeller, TESQuest *apQuest) {
    if (!apQuest->FillAliases(0, 0, 0))
        apQuest->SetEnabled(false);
    else
        apStoryTeller->BeginStartUpQuest(apQuest);
}

RunQuestsFunctor::RunQuestsFunctor(BGSStoryTeller *apStoryTeller) : pStoryTeller(apStoryTeller) {}

}  // namespace
