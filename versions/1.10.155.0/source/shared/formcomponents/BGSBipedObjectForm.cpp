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

bool BGSBipedObjectForm::FillsMatchingBipedSlots(BGSBipedObjectForm *apOtherBiped) {
    return (bipedModelData.iBipedObjectSlots & apOtherBiped->bipedModelData.iBipedObjectSlots) != 0;
}

void BGSBipedObjectForm::SetFillsBipedSlot(BIPED_OBJECT aeBipedSlot, bool abVal) {
    if (abVal)
        bipedModelData.iBipedObjectSlots |= 1 << aeBipedSlot;
    else
        bipedModelData.iBipedObjectSlots &= ~(1 << aeBipedSlot);
}
