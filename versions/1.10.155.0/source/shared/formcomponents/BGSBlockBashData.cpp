#include "shared/formcomponents/bgsblockbashdata.h"

BGSBlockBashData::BGSBlockBashData() : pBlockBashImpactDataSet(0), pAltBlockMaterialType(0) {}

void BGSBlockBashData::InitializeDataComponent() {
    pBlockBashImpactDataSet = 0;
    pAltBlockMaterialType = 0;
}

void BGSBlockBashData::ClearDataComponent() {}
