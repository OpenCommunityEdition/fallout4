#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.local.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Gameplay\\BGSImpactDataSet.cpp"

BGSImpactDataSet::~BGSImpactDataSet() {}

#ifndef BETAVERSION
void BGSImpactDataSet::CreateDefaultImpactDataSet() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 58);
    pDefaultImpactDataSet = dynamic_cast<BGSImpactDataSet *>(GetFormByNumericID(630));
    if (!pDefaultImpactDataSet) {
        pDefaultImpactDataSet = new BGSImpactDataSet;
        pDefaultImpactDataSet->SetFormID(630, true);
        pDefaultImpactDataSet->SetFormEditorID("DefaultImpactDataSet");
        TESDataHandler::QInstance().AddFormToDataHandler(pDefaultImpactDataSet);
    }
}
#endif

namespace {

ImpactDataSetUtilFunctor::ImpactDataSetUtilFunctor(BSTHashMap<const BGSMaterialType *, BGSImpactData *> &arImpactMap) : rImpactMap(arImpactMap) {}

}  // namespace

BGSImpactData *BGSImpactDataSet::GetImpactData(unsigned int apType) {
    return GetImpactData(BGSMaterialType::GetMaterialFromID(apType));
}
