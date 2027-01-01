#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesweightform.h"

TESWeightForm::TESWeightForm() : fWeight(0.0f) {}

TESWeightForm::~TESWeightForm() {}

void TESWeightForm::InitializeDataComponent() {
    fWeight = 0.0f;
}

void TESWeightForm::ClearDataComponent() {}

void TESWeightForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESWeightForm *pCopy = dynamic_cast<TESWeightForm *>(apCopyFC);
    if (pCopy)
        SetFormWeight(pCopy->fWeight);
}
