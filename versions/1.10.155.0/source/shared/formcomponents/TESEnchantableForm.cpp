#include <string.h>
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/enchantmentitem.h"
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

void TESEnchantableForm::InitComponent(TESForm *apOwner) {
    if (pFormEnchanting) {
        unsigned int tempint = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pFormEnchanting));
        if (apOwner) {
            TESFile *file = apOwner->GetFile(-1);
            TESForm::AddCompileIndex(tempint, file);
        }
        pFormEnchanting = dynamic_cast<EnchantmentItem *>(TESForm::GetFormByNumericID(tempint));
        if (!pFormEnchanting && apOwner)
            apOwner->GetFormEditorIDLength();
        if (pFormEnchanting && apOwner && !pFormEnchanting->IsValidEnchantForObject(apOwner))
            pFormEnchanting = 0;
    }
}
