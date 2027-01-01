#include "shared/formcomponents/bgsperkrankarray.h"

BGSPerkRankArray::BGSPerkRankArray() : pPerksA(0), uiPerkCount(0) {}

BGSPerkRankArray::~BGSPerkRankArray() {
    ClearPerks(false);
}

void BGSPerkRankArray::InitializeDataComponent() {}

void BGSPerkRankArray::ClearDataComponent() {
    ClearPerks(false);
}
