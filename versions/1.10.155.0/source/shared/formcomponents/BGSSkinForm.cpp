#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsskinform.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

BGSSkinForm::BGSSkinForm() : pFormSkin(0) {}

void BGSSkinForm::InitializeDataComponent() {
    pFormSkin = 0;
}

void BGSSkinForm::ClearDataComponent() {}

void BGSSkinForm::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSSkinForm *pcopy = dynamic_cast<BGSSkinForm *>(apCopyFC);
    if (pcopy)
        SetFormSkin(pcopy->pFormSkin);
}

const char *BGSSkinForm::GetFormSkinEditorID() {
    if (pFormSkin)
        return pFormSkin->GetFormEditorID();
    return "";
}
