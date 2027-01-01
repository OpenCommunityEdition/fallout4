#include "bscore/bscoretypes.h"
#include "game/ai/perks.h"
#include "game/ai/perks.local.h"

namespace {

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

}  // namespace
