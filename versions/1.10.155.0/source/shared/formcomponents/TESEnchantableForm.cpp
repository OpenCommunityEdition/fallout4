#include <string.h>
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/magic/magicsystemdefs.h"

TESEnchantableForm::TESEnchantableForm() {
    SetCastingType(MagicSystem::CASTING_COUNT);
    iAmountofEnchantment = 0;
    memset(&pFormEnchanting, 0, 8);
}

void TESEnchantableForm::InitializeDataComponent() {
    eCastingType = 3;
    iAmountofEnchantment = 0;
    pFormEnchanting = 0;
}

void TESEnchantableForm::ClearDataComponent() {}

void TESEnchantableForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESEnchantableForm *pEnchantableForm = dynamic_cast<TESEnchantableForm *>(apCopyFC);
    if (pEnchantableForm) {
        pFormEnchanting = pEnchantableForm->pFormEnchanting;
        iAmountofEnchantment = pEnchantableForm->iAmountofEnchantment;
        eCastingType = static_cast<unsigned short>(pEnchantableForm->GetCastingType());
    }
}
