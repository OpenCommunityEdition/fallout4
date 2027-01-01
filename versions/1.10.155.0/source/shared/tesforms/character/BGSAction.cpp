#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgskeyword.h"

BGSAction::BGSAction() {
    SetFormType(AACT_ID);
    SetInitialized(true);
    uiIndex = uiActionCount;
    ++uiActionCount;
}

BGSAction::~BGSAction() {
    BGSKeyword::ClearData();
}
