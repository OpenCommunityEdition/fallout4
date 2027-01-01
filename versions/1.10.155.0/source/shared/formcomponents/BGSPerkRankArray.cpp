#include "bscore/bscoretypes.h"
#include "shared/formcomponents/bgsperkrankarray.h"
#include "shared/formcomponents/bgsperkrankarray.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsperk.h"

BGSPerkRankArray::BGSPerkRankArray() : pPerksA(0), uiPerkCount(0) {}

BGSPerkRankArray::~BGSPerkRankArray() {
    ClearPerks(false);
}

void BGSPerkRankArray::InitializeDataComponent() {}

void BGSPerkRankArray::ClearDataComponent() {
    ClearPerks(false);
}

namespace {

InitItemPerkRankDataVisitor::InitItemPerkRankDataVisitor(TESForm *apOwner) : pOwner(apOwner) {}

}  // namespace

void BGSPerkRankArray::ForEachPerk(PerkRankVisitor &arVisitor) {
    if (pPerksA) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        unsigned int i = 0;
        while (i < uiPerkCount && eresult == BSContainer::Continue) {
            eresult = arVisitor(&pPerksA[i]);
            ++i;
        }
    }
}
