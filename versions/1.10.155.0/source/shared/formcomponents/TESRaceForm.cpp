#include "shared/formcomponents/tesraceform.h"
#include "shared/tesforms/character/tesrace.h"

TESRaceForm::TESRaceForm() : pFormRace(0) {}

void TESRaceForm::InitializeDataComponent() {
    pFormRace = 0;
}

void TESRaceForm::ClearDataComponent() {}

bool TESRaceForm::SwitchRace(TESRace *apRace) {
    pFormRace = apRace;
    return true;
}
