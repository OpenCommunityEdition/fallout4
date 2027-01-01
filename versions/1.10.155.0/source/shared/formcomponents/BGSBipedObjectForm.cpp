#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bipedanimdef.h"

BGSBipedObjectForm::BGSBipedObjectForm() {
    bipedModelData.iBipedObjectSlots = 0;
}

BGSBipedObjectForm::~BGSBipedObjectForm() {}

void BGSBipedObjectForm::InitializeDataComponent() {
    bipedModelData.iBipedObjectSlots = 0;
}

void BGSBipedObjectForm::ClearDataComponent() {}

void BGSBipedObjectForm::InitComponent(TESForm *a0) {}

void BGSBipedObjectForm::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSBipedObjectForm *pBipedObjectForm = dynamic_cast<BGSBipedObjectForm *>(apCopyFC);
    if (pBipedObjectForm)
        bipedModelData.iBipedObjectSlots = pBipedObjectForm->bipedModelData.iBipedObjectSlots;
}

bool BGSBipedObjectForm::FillsMatchingBipedSlots(BGSBipedObjectForm *apOtherBiped) {
    return (bipedModelData.iBipedObjectSlots & apOtherBiped->bipedModelData.iBipedObjectSlots) != 0;
}

bool BGSBipedObjectForm::FillsBipedSlot(BIPED_OBJECT aeBipedSlot) const {
    if (aeBipedSlot >= BIPED_OBJECT_EDITOR_COUNT)
        return false;
    return bipedModelData.iBipedObjectSlots & 1 << aeBipedSlot ? true : false;
}

void BGSBipedObjectForm::SetFillsBipedSlot(BIPED_OBJECT aeBipedSlot, bool abVal) {
    if (abVal)
        bipedModelData.iBipedObjectSlots |= 1 << aeBipedSlot;
    else
        bipedModelData.iBipedObjectSlots &= ~(1 << aeBipedSlot);
}
