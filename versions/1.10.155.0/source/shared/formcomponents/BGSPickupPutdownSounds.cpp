#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"

BGSPickupPutdownSounds::BGSPickupPutdownSounds() : pPickupSound(0), pPutdownSound(0) {}

BGSPickupPutdownSounds::~BGSPickupPutdownSounds() {}

void BGSPickupPutdownSounds::InitializeDataComponent() {
    pPickupSound = 0;
    pPutdownSound = 0;
}

void BGSPickupPutdownSounds::ClearDataComponent() {}

void BGSPickupPutdownSounds::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSPickupPutdownSounds *pcopy = dynamic_cast<BGSPickupPutdownSounds *>(apCopyFC);
    if (pcopy) {
        SetPickupSound(pcopy->pPickupSound);
        SetPutdownSound(pcopy->pPutdownSound);
    }
}
