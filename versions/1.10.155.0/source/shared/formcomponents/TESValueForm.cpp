#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"

TESValueForm::TESValueForm() : iValue(0) {}

TESValueForm::~TESValueForm() {}

void TESValueForm::InitializeDataComponent() {
    iValue = 0;
}

void TESValueForm::ClearDataComponent() {}

void TESValueForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESValueForm *pValueForm = dynamic_cast<TESValueForm *>(apCopyFC);
    if (pValueForm) {
        iValue = pValueForm->iValue;
        TESForm *pForm = dynamic_cast<TESForm *>(this);
        if (pForm)
            pForm->AddChange(2);
    }
}

void TESValueForm::SetFormValue(int aiValue) {
    iValue = aiValue;
    TESForm *pForm = dynamic_cast<TESForm *>(this);
    if (pForm)
        pForm->AddChange(2);
}
