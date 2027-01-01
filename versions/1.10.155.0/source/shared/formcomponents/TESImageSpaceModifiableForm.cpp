#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesimagespacemodifiableform.h"

TESImageSpaceModifiableForm::TESImageSpaceModifiableForm() : pFormImageSpaceModifying(0) {}

void TESImageSpaceModifiableForm::InitializeDataComponent() {
    pFormImageSpaceModifying = 0;
}

void TESImageSpaceModifiableForm::ClearDataComponent() {}

void TESImageSpaceModifiableForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESImageSpaceModifiableForm *pImageSpaceModifiableForm = dynamic_cast<TESImageSpaceModifiableForm *>(apCopyFC);
    if (pImageSpaceModifiableForm)
        pFormImageSpaceModifying = pImageSpaceModifiableForm->pFormImageSpaceModifying;
}
