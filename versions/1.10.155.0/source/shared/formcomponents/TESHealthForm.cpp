#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/teshealthform.h"

TESHealthForm::TESHealthForm() : uiHealth(100) {}

TESHealthForm::~TESHealthForm() {}

void TESHealthForm::InitializeDataComponent() {
    uiHealth = 100;
}

void TESHealthForm::ClearDataComponent() {}

void TESHealthForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESHealthForm *pHealthForm = dynamic_cast<TESHealthForm *>(apCopyFC);
    if (pHealthForm)
        uiHealth = pHealthForm->uiHealth;
}
