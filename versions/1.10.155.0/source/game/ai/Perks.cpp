#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "game/ai/actor.h"
#include "game/ai/perks.h"
#include "game/ai/perks.local.h"
#include "game/misc/taskqueueinterface.h"
#include "shared/tesforms/character/bgsperk.h"

void Perks::ForEachPerk(PerkRankVisitor &arVisitor) {
    if (pPerkRankA)
        pPerkRankA->ForEach(arVisitor);
}

namespace {

AddTemporaryPerkVisitor::AddTemporaryPerkVisitor(Actor *apActor, BGSPerk *apPerk) : pActor(apActor), pPerk(apPerk), bFound(false) {}

bool AddTemporaryPerkVisitor::QFound() const {
    return bFound;
}

BSContainer::ForEachResult AddTemporaryPerkVisitor::operator()(ReferenceCountedPerk &arItem) {
    if (arItem.pPerk == pPerk) {
        ++arItem.uiCount;
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

RemoveTemporaryPerkVisitor::RemoveTemporaryPerkVisitor(Actor *apActor, BGSPerk *apPerk) : pActor(apActor), pPerk(apPerk), uiIndex(0),
                                                       uiFound(0xFFFFFFFF) {}

unsigned int RemoveTemporaryPerkVisitor::QFoundIndex() const {
    return uiFound;
}

BSContainer::ForEachResult RemoveTemporaryPerkVisitor::operator()(ReferenceCountedPerk &arItem) {
    if (arItem.pPerk == pPerk) {
        --arItem.uiCount;
        if (arItem.uiCount == 0)
            uiFound = uiIndex;
        return BSContainer::Stop;
    }
    ++uiIndex;
    return BSContainer::Continue;
}

bool FindReferenceCountedPerk(const ReferenceCountedPerk &arItem, BGSPerk *apPerk) {
    return arItem.pPerk == apPerk;
}

}  // namespace

void Perks::RemovePerk(Actor &arOwner, BGSPerk *apPerk) {
    if (apPerk) {
        if (pPerkRankA && pPerkRankA->QSize() != 0)
            TaskQueueInterface::GetInstance()->QueueRemovePerk(&arOwner, apPerk, false);
        else if (pPermanentPerksA) {
            if (pPermanentPerksA->QSize() != 0 || (pTemporaryPerksA && pTemporaryPerksA->QSize() != 0))
                TaskQueueInterface::GetInstance()->QueueRemovePerk(&arOwner, apPerk, false);
        } else if (pTemporaryPerksA && pTemporaryPerksA->QSize() != 0)
            TaskQueueInterface::GetInstance()->QueueRemovePerk(&arOwner, apPerk, false);
    }
}

void Perks::RemoveTemporaryPerk(Actor &arOwner, BGSPerk *apPerk) {
    if (apPerk)
        TaskQueueInterface::GetInstance()->QueueRemovePerk(&arOwner, apPerk, true);
}
