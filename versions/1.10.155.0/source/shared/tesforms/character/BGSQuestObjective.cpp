#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/memorymanager.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/bgsquestobjective.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"

namespace ObjectiveState { namespace { BSTEventSource<Event> &QEventSource(); } }

namespace ObjectiveState {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ObjectiveState

BGSQuestObjective::BGSQuestObjective() : usIndex(0) {
    strDisplayText.SetString("");
    bInitialized = false;
    cState = 0;
    pOwnerQuest = 0;
    uiFlags = 0;
    uiNumTargets = 0;
    pTargetsA = 0;
}

BGSQuestObjective::~BGSQuestObjective() {
    ClearTargetList();
}

void BGSQuestObjective::InitializeData() {
    usIndex = 0;
    strDisplayText.SetString("");
    bInitialized = false;
    cState = 0;
    pOwnerQuest = 0;
    uiFlags = 0;
    uiNumTargets = 0;
    pTargetsA = 0;
}

void BGSQuestObjective::ClearData() {
    ClearTargetList();
}

void BGSQuestObjective::InitItem(TESQuest *apUser) {
    if (!bInitialized) {
        pOwnerQuest = apUser;
        for (unsigned int i = 0; i < uiNumTargets; ++i)
            pTargetsA[i]->InitItem(apUser);
        bInitialized = true;
    }
}

void BGSQuestObjective::Load(TESFile *apFile) {
    CHUNK_ID chunkid = apFile->GetTESChunk();
    if (!chunkid)
        return;
    for (;;) {
        switch (chunkid) {
        case QOBJ_ID:
            if (apFile->GetChunkSize() == 4) {
                unsigned int buffer = 0;
                apFile->GetChunkData(&buffer, 4);
                usIndex = buffer;
            } else {
                apFile->GetChunkData(&usIndex, 2);
            }
            break;
        case FNAM_ID:
            apFile->GetChunkData(&uiFlags, 4);
            break;
        case NNAM_ID:
            strDisplayText.LoadChunk(*apFile);
            return;
        }
        if (!apFile->NextChunk())
            return;
        chunkid = apFile->GetTESChunk();
        if (!chunkid)
            return;
    }
}

void BGSQuestObjective::AddTarget(TESQuestTarget *apTarget) {
    if (apTarget) {
        TESQuestTarget **pnewtargetsA = new TESQuestTarget *[uiNumTargets + 1];
        for (unsigned int i = 0; i < uiNumTargets; ++i)
            pnewtargetsA[i] = pTargetsA[i];
        pnewtargetsA[uiNumTargets] = apTarget;
        ++uiNumTargets;
        delete[] pTargetsA;
        pTargetsA = pnewtargetsA;
    }
}

void BGSQuestObjective::ClearTargetList() {
    if (pTargetsA) {
        unsigned int i = 0;
        if (i < uiNumTargets) {
            do {
                TESQuestTarget *target = pTargetsA[i];
                delete target;
                ++i;
            } while (i < uiNumTargets);
        }
        TESQuestTarget **targets = pTargetsA;
        delete[] targets;
        pTargetsA = 0;
        uiNumTargets = 0;
    }
}

namespace {

template <class T, class U>
TargetListUpdater<T, U>::TargetListUpdater(BSTArray<TESQuestTarget *, U> &arToFill, TESQuest *apOwnerQuest, ConditionCheckParams &arParamData,
                                           bool abPath)
    : ArrayToFill(arToFill), pOwnerQuest(apOwnerQuest), ParamData(arParamData), bPath(abPath) {
}

template <class T, class U>
BSContainer::ForEachResult TargetListUpdater<T, U>::operator()(TESQuestTarget *apTarget) {
    unsigned int uiindex = Find(ArrayToFill, apTarget);
    apTarget->UpdateTargetArray(*pOwnerQuest, &ParamData, bPath);
    if (!apTarget->IsEmpty()) {
        if (uiindex == 0xFFFFFFFF)
            ArrayToFill.Add(apTarget);
    } else if (uiindex != 0xFFFFFFFF) {
        ArrayToFill.RemoveFast(uiindex);
    }
    return BSContainer::Continue;
}

}  // namespace

void BGSQuestObjective::UpdateCurrentTargetList(QuestTargetArray &arTargetArray, bool abPath) {
    if (cState == QOS_DISPLAYED) {
        ConditionCheckParams paramdata;
        paramdata.InitFromForm(pOwnerQuest);
        TargetListUpdater<TESQuestTarget *, BSTArrayHeapAllocator> updater(arTargetArray, pOwnerQuest, paramdata, abPath);
        VisitTargets(updater);
    }
}

void BGSQuestObjective::UpdateCurrentTargetList(BSScrapArray<TESQuestTarget *> &arTargetArray, bool abPath) {
    if (cState == QOS_DISPLAYED) {
        ConditionCheckParams paramdata;
        paramdata.InitFromForm(pOwnerQuest);
        TargetListUpdater<TESQuestTarget *, BSScrapArrayAllocator> updater(arTargetArray, pOwnerQuest, paramdata, abPath);
        VisitTargets(updater);
    }
}

SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
