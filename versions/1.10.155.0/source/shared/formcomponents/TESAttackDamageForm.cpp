#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesattackdamageform.h"

TESAttackDamageForm::TESAttackDamageForm() : usAttackDamage(0) {}

TESAttackDamageForm::~TESAttackDamageForm() {}

void TESAttackDamageForm::InitializeDataComponent() {
    usAttackDamage = 0;
}

void TESAttackDamageForm::ClearDataComponent() {}

void TESAttackDamageForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESAttackDamageForm *pAttackDamageForm = dynamic_cast<TESAttackDamageForm *>(apCopyFC);
    if (pAttackDamageForm)
        usAttackDamage = pAttackDamageForm->usAttackDamage;
}
