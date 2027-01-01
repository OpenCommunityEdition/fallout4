#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgscraftingusesound.h"
#include "shared/formcomponents/tesform.h"

BGSCraftingUseSound::BGSCraftingUseSound() : pCraftingUseSound(0) {}

BGSCraftingUseSound::~BGSCraftingUseSound() {}

void BGSCraftingUseSound::InitializeDataComponent() {
    pCraftingUseSound = 0;
}

void BGSCraftingUseSound::ClearDataComponent() {}

void BGSCraftingUseSound::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner) {
    if (apCopyFC)
        pCraftingUseSound = static_cast<BGSCraftingUseSound *>(apCopyFC)->pCraftingUseSound;
}
