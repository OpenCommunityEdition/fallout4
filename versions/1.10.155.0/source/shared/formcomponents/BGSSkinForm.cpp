#include "shared/formcomponents/bgsskinform.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

BGSSkinForm::BGSSkinForm() : pFormSkin(0) {}

void BGSSkinForm::InitializeDataComponent() {
    pFormSkin = 0;
}

void BGSSkinForm::ClearDataComponent() {}

const char * BGSSkinForm::GetFormSkinEditorID() {
    if (pFormSkin)
        return pFormSkin->GetFormEditorID();
    return "";
}
