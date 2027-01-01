#include "shared/extradata/containeritemextra.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/teshealthform.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/tesglobal.h"

ContainerItemExtra::ContainerItemExtra() {
    pOwnerForm = 0;
    pOwnerGlobal = 0;
    fHealthMult = 1.0f;
}

ContainerItemExtra::~ContainerItemExtra() {
}

bool ContainerItemExtra::Compare(const ContainerItemExtra *apCompare) const {
    if (!apCompare)
        return true;
    if (pOwnerForm != apCompare->pOwnerForm)
        return true;
    if (pOwnerGlobal != apCompare->pOwnerGlobal)
        return true;
    if (fHealthMult != apCompare->fHealthMult)
        return true;
    return false;
}

void ContainerItemExtra::Copy(const ContainerItemExtra *apCopy) {
    if (!apCopy)
        return;
    pOwnerForm = apCopy->pOwnerForm;
    pOwnerGlobal = apCopy->pOwnerGlobal;
    fHealthMult = apCopy->fHealthMult;
}

bool ContainerItemExtra::IsDefault() const {
    return !pOwnerForm && fHealthMult == 1.0f;
}

bool ContainerItemExtra::IsEmpty() const {
    return !pOwnerForm && fHealthMult == 1.0f;
}

TESForm *ContainerItemExtra::GetOwnerForm() {
    return pOwnerForm;
}

TESNPC *ContainerItemExtra::GetOwnerNPC() {
    TESForm *pForm = pOwnerForm;
    if (pForm && pForm->GetFormTypeAsChar() == 45)
        return static_cast<TESNPC *>(pForm);
    return 0;
}

void ContainerItemExtra::SetOwnerNPC(TESNPC *apNPC) {
    TESForm *old = pOwnerForm;
    if (old) {
        if (old->GetFormTypeAsChar() == 45) {
            pOwnerForm = apNPC;
        } else {
            pOwnerGlobal = 0;
            pOwnerForm = apNPC;
        }
    } else {
        pOwnerForm = apNPC;
    }
}

TESGlobal *ContainerItemExtra::GetOwnerGlobal() {
    if (pOwnerForm && pOwnerForm->GetFormTypeAsChar() == 45)
        return pOwnerGlobal;
    return 0;
}

void ContainerItemExtra::SetOwnerGlobal(TESGlobal *apGlobal) {
    if (pOwnerForm && pOwnerForm->GetFormTypeAsChar() == 45)
        pOwnerGlobal = apGlobal;
}

TESFaction *ContainerItemExtra::GetOwnerFaction() {
    TESForm *pForm = pOwnerForm;
    if (pForm && pForm->GetFormTypeAsChar() == 14)
        return static_cast<TESFaction *>(pForm);
    return 0;
}

void ContainerItemExtra::SetOwnerFaction(TESFaction *apFaction) {
    TESForm *old = pOwnerForm;
    if (old) {
        if (old->GetFormTypeAsChar() == 14) {
            pOwnerForm = apFaction;
        } else {
            pOwnerGlobal = 0;
            pOwnerForm = apFaction;
        }
    } else {
        pOwnerForm = apFaction;
    }
}

int ContainerItemExtra::GetOwnerFactionRank() {
    if (pOwnerForm && pOwnerForm->GetFormTypeAsChar() == 14)
        return iOwnerRank;
    return -1;
}

void ContainerItemExtra::SetOwnerFactionRank(int aiRank) {
    if (pOwnerForm && pOwnerForm->GetFormTypeAsChar() == 14)
        iOwnerRank = aiRank;
}

bool ContainerItemExtra::CanFormHaveHealthData(TESForm *apForm) {
    return apForm && TESHealthForm::GetFormHealth(apForm, 0);
}
