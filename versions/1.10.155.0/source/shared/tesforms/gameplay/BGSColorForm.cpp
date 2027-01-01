#include "shared/tesforms/gameplay/bgscolorform.h"

void BGSColorForm::InitializeData() {
    uiColor = 0;
    uiFlags = 0;
}

void BGSColorForm::ClearData() {
    uiColor = 0;
    uiFlags = 0;
    Conditions.ClearAllConditionItems();
}
