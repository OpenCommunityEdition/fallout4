#include "shared/tesforms/character/bgsentrypointfunction.h"

BGSEntryPointFunctionData::BGSEntryPointFunctionData() : pParent(0), ID(0xFFFF) {}

void BGSEntryPointFunctionData::SetID(unsigned short aID) {
    ID = aID;
}

void BGSEntryPointFunctionDataActivateChoice::InitializeData() {
    usFlags = 0;
    ActivateChoiceLabel.SetString(0);
}

void BGSEntryPointFunctionDataActivateChoice::SetLabel(const char *apLabel) {
    ActivateChoiceLabel.SetString(apLabel);
}
