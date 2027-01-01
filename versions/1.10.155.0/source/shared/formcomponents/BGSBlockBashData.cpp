#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsblockbashdata.h"

BGSBlockBashData::BGSBlockBashData() : pBlockBashImpactDataSet(0), pAltBlockMaterialType(0) {}

void BGSBlockBashData::InitializeDataComponent() {
    pBlockBashImpactDataSet = 0;
    pAltBlockMaterialType = 0;
}

void BGSBlockBashData::ClearDataComponent() {}

void BGSBlockBashData::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSBlockBashData *pcopy = dynamic_cast<BGSBlockBashData *>(apCopyFC);
    if (pcopy) {
        pBlockBashImpactDataSet = pcopy->pBlockBashImpactDataSet;
        pAltBlockMaterialType = pcopy->pAltBlockMaterialType;
    }
}
