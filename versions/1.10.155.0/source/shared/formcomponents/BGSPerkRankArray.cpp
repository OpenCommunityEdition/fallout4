#include "shared/formcomponents/bgsperkrankarray.h"
#include "shared/formcomponents/bgsperkrankarray.local.h"
#include "shared/formcomponents/tesform.h"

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
