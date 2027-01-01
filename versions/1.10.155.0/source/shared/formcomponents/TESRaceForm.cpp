#include "shared/formcomponents/tesraceform.h"
#include "shared/tesforms/character/tesrace.h"

TESRaceForm::TESRaceForm() : pFormRace(0) {}

void TESRaceForm::InitializeDataComponent() {
    pFormRace = 0;
}

void TESRaceForm::ClearDataComponent() {}

const char * TESRaceForm::GetFormRaceEditorID() {
    if (pFormRace)
        return pFormRace->GetFormEditorID();
    return "";
}

bool TESRaceForm::SwitchRace(TESRace *apRace) {
    pFormRace = apRace;
    return true;
}
