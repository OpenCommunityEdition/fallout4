#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/ai/actor.h"
#include "game/interface/uiutils.local.h"
#include "game/misc/mainstatus.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/bgsperk.local.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace PerkAdded { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace { extern MainStatusHandler theMainStatusHandler; }
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace { extern NiPointer<TESObjectREFR> spTempConditionsRefG; }

namespace {

BSEventNotifyControl MainStatusHandler::ProcessEvent(const MainStatus::StageEvent &arEvt, BSTEventSource<MainStatus::StageEvent> *apSrc) {
    if (arEvt.QStage() == MainStatus::StageEvent::InitialLoad)
        BGSPerk::ValidatePerkChains();
    return Continue;
}

}  // namespace

namespace PerkAdded {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PerkAdded

BSContainer::ForEachResult BGSPerk::FindPerkInRanksVisitor::operator()(PerkRankData *apPerkRankData) {
    if (apPerkRankData && apPerkRankData->pPerk == pPerk) {
        pResult = apPerkRankData;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult BGSPerk::AddPerkVisitor::operator()(PerkRankData *apPerkRankData) {
    if (apPerkRankData && apPerkRankData->pPerk == pPerk && apPerkRankData->cCurrentRank != cRank && cRank <= pPerk->Data.cNumRanks) {
        TaskQueueInterface::GetInstance()->QueueApplyPerk(pOwner, pPerk, apPerkRankData->cCurrentRank, cRank);
        apPerkRankData->cCurrentRank = cRank;
        bApplied = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult BGSPerk::ApplyPerksVisitor::operator()(PerkRankData *apPerkRankData) {
    if (apPerkRankData && apPerkRankData->pPerk)
        TaskQueueInterface::GetInstance()->QueueApplyPerk(pOwner, apPerkRankData->pPerk, 0, apPerkRankData->cCurrentRank);
    return BSContainer::Continue;
}

bool PerkRankData::operator==(const PerkRankData &arCompare) {
    return pPerk == arCompare.pPerk && cCurrentRank == arCompare.cCurrentRank;
}

BGSPerkEntry::BGSPerkEntry() : cRank(0), cPriority(0) {}

BGSPerkEntry::~BGSPerkEntry() {}

void BGSPerkEntry::InitializeFromSaveData(PerkEntrySaveData *apSaveData) {
    cRank = apSaveData->cRank;
    cPriority = apSaveData->cPriority;
}

BGSPerkEntry *BGSPerkEntry::CreatePerkEntryOfType(PERK_ENTRY_TYPE aePerkEntryType, BGSPerk *apParent) {
    BGSPerkEntry *pretVal = nullptr;
    switch (aePerkEntryType) {
    case PERK_ENTRY_TYPE_QUEST:
        pretVal = new BGSQuestPerkEntry;
        break;
    case PERK_ENTRY_TYPE_ABILITY:
        pretVal = new BGSAbilityPerkEntry;
        break;
    case PERK_ENTRY_TYPE_ENTRY_POINT:
        pretVal = new BGSEntryPointPerkEntry;
        break;
    }
    if (pretVal)
        pretVal->SetParent(apParent);
    return pretVal;
}

void BGSPerkEntry::SetParent(BGSPerk *apPerk) {}

unsigned short BGSPerkEntry::GetID() const {
    return 0xFFFF;
}

BGSQuestPerkEntry::BGSQuestPerkEntry() {
    Data.pQuest = 0;
    Data.uiQuestStage = 0;
}

BGSAbilityPerkEntry::BGSAbilityPerkEntry() : pAbility(0) {}

BGSEntryPointPerkEntry::BGSEntryPointPerkEntry() : pFunctionData(0), pConditionsArray(0), pParent(0) {
    Data.cEntryPoint = 0;
    Data.cFunction = 0;
    Data.cNumConditions = 0;
}

namespace {

BSSpinLock ConditionLock;

}  // namespace

void BGSPerk::Init() {
    MainStatus::RegisterForStageEvents(&theMainStatusHandler);
}

void BGSPerk::Kill() {
    if (spTempConditionsRefG) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(spTempConditionsRefG->GetHandle());
        spTempConditionsRefG = 0;
    }
}

void BGSEntryPointPerkEntry::SetParent(BGSPerk *apParent) {
    pParent = apParent;
    if (pFunctionData)
        pFunctionData->SetParentPerk(apParent);
}

unsigned short BGSEntryPointPerkEntry::GetID() const {
    if (pFunctionData)
        return pFunctionData->GetID();
    return 0xFFFF;
}

void BGSEntryPointPerkEntry::SetConditionParams(ConditionCheckParams &arParams, BGSObjectInstance **apFilterForms) {
    BGSEntryPoint::SetConditionParams(static_cast<BGSEntryPoint::ENTRY_POINT>(Data.cEntryPoint), arParams, apFilterForms);
}

void BGSPerk::InitializeData() {
    Data.bTrait = false;
    Data.cLevel = 0;
    Data.cNumRanks = 1;
    Data.bPlayable = true;
    Data.bHidden = false;
    pNextPerk = 0;
    pSound = 0;
}

namespace {

InitItemsPerkVisitor::InitItemsPerkVisitor(BGSPerk *apPerk) : pPerk(apPerk) {}

BSContainer::ForEachResult InitItemsPerkVisitor::operator()(BGSPerkEntry *apPerkEntry) {
    if (apPerkEntry)
        apPerkEntry->InitItem(pPerk);
    return BSContainer::Continue;
}

ApplyPerkVisitor::ApplyPerkVisitor(Actor *apActor, unsigned char acOldRank, unsigned char acNewRank) : pActor(apActor),
                                   cOldRank(acOldRank), cNewRank(acNewRank) {}

BSContainer::ForEachResult ApplyPerkVisitor::operator()(BGSPerkEntry *apPerkEntry) {
    if (apPerkEntry) {
        if (apPerkEntry->GetRank() + 1 == cOldRank)
            apPerkEntry->RemovePerkEntry(pActor);
        else if (apPerkEntry->GetRank() + 1 == cNewRank)
            apPerkEntry->ApplyPerkEntry(pActor);
    }
    return BSContainer::Continue;
}

RemovePerkVisitor::RemovePerkVisitor(Actor *apActor) : pActor(apActor) {}

BSContainer::ForEachResult RemovePerkVisitor::operator()(BGSPerkEntry *apPerkEntry) {
    if (apPerkEntry)
        apPerkEntry->RemovePerkEntry(pActor);
    return BSContainer::Continue;
}

ApplyPerkEntryPointsVisitor::ApplyPerkEntryPointsVisitor(Actor *apActor, unsigned char acRank) : pActor(apActor), cRank(acRank) {}

BSContainer::ForEachResult ApplyPerkEntryPointsVisitor::operator()(BGSPerkEntry *apPerkEntry) {
    if (apPerkEntry && apPerkEntry->GetRank() + 1 == cRank && apPerkEntry->GetType() == PERK_ENTRY_TYPE_ENTRY_POINT)
        apPerkEntry->ApplyPerkEntry(pActor);
    return BSContainer::Continue;
}

}  // namespace

int BGSPerk::PerkEntryRankSortFunction(BGSPerkEntry *apPerkEntry1, BGSPerkEntry *apPerkEntry2) {
    if (apPerkEntry1->GetRank() < apPerkEntry2->GetRank())
        return -1;
    if (apPerkEntry1->GetRank() > apPerkEntry2->GetRank())
        return 1;
    if (apPerkEntry1->GetPriority() <= apPerkEntry2->GetPriority()) {
        if (apPerkEntry1->GetPriority() >= apPerkEntry2->GetPriority()) {
            if (apPerkEntry1->GetType() < apPerkEntry2->GetType())
                return -1;
            return apPerkEntry1->GetType() > apPerkEntry2->GetType() ? 1 : 0;
        }
        return 1;
    }
    return -1;
}

void BGSPerk::RevertPerk(Actor *apActor, unsigned char acRank) {
    if (acRank != 0) {
        if (acRank > 1)
            ApplyPerk(apActor, acRank, acRank - 1);
        else
            RemovePerk(apActor);
    }
}
