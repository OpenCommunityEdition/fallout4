#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/tesforms/character/tesrace.h"

TESRaceForm::TESRaceForm() : pFormRace(0) {}

void TESRaceForm::InitializeDataComponent() {
    pFormRace = 0;
}

void TESRaceForm::ClearDataComponent() {}

void TESRaceForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESRaceForm *pRaceForm = dynamic_cast<TESRaceForm *>(apCopyFC);
    if (pRaceForm)
        pFormRace = pRaceForm->pFormRace;
}

TESRace *TESRaceForm::GetFormRace(TESForm *apForm) {
    TESRaceForm *pRaceForm = dynamic_cast<TESRaceForm *>(apForm);
    if (pRaceForm)
        return pRaceForm->pFormRace;
    return 0;
}

const char *TESRaceForm::GetFormRaceEditorID() {
    if (pFormRace)
        return pFormRace->GetFormEditorID();
    return "";
}

const char *TESRaceForm::GetFormRaceEditorID(TESForm *apForm) {
    TESRaceForm *pRaceForm = dynamic_cast<TESRaceForm *>(apForm);
    if (pRaceForm && pRaceForm->pFormRace)
        return pRaceForm->pFormRace->GetFormEditorID();
    return "";
}

bool TESRaceForm::SwitchRace(TESRace *apRace) {
    pFormRace = apRace;
    return true;
}
