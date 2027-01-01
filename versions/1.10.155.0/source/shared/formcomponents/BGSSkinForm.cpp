#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsskinform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

BGSSkinForm::BGSSkinForm() : pFormSkin(0) {}

void BGSSkinForm::InitializeDataComponent() {
    pFormSkin = 0;
}

void BGSSkinForm::ClearDataComponent() {}

TESObjectARMO *BGSSkinForm::QFormSkin(TESForm *apForm) {
    BGSSkinForm *pSkinForm = dynamic_cast<BGSSkinForm *>(apForm);
    if (pSkinForm)
        return pSkinForm->pFormSkin;
    return 0;
}

void BGSSkinForm::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSSkinForm *pSkinForm = dynamic_cast<BGSSkinForm *>(apCopyFC);
    if (pSkinForm)
        pFormSkin = pSkinForm->pFormSkin;
}

const char *BGSSkinForm::GetFormSkinEditorID() {
    if (pFormSkin)
        return pFormSkin->GetFormEditorID();
    return "";
}

const char *BGSSkinForm::GetFormSkinEditorID(TESForm *apForm) {
    BGSSkinForm *pSkinForm = dynamic_cast<BGSSkinForm *>(apForm);
    if (pSkinForm && pSkinForm->pFormSkin)
        return pSkinForm->pFormSkin->GetFormEditorID();
    return "";
}
