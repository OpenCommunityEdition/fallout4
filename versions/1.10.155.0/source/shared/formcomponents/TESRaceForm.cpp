#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/tesforms/character/tesrace.h"

TESRaceForm::TESRaceForm() : pFormRace(0) {}

void TESRaceForm::InitializeDataComponent() {
    pFormRace = 0;
}

void TESRaceForm::ClearDataComponent() {}

void TESRaceForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESRaceForm *pcopy = dynamic_cast<TESRaceForm *>(apCopyFC);
    if (pcopy)
        SetFormRace(pcopy->pFormRace);
}

bool TESRaceForm::SwitchRace(TESRace *apRace) {
    pFormRace = apRace;
    return true;
}
