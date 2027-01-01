#include "shared/formcomponents/tesreactionform.h"

TESReactionForm::~TESReactionForm() {
    FreeReactionList();
}

void TESReactionForm::InitializeDataComponent() {
    m_cGroupFormType = 14;
}

void TESReactionForm::ClearDataComponent() {
    FreeReactionList();
}
