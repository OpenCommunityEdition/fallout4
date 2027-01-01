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
    BGSPickupPutdownSounds *pPickupPutdownSounds = dynamic_cast<BGSPickupPutdownSounds *>(apCopyFC);
    if (pPickupPutdownSounds) {
        pPickupSound = pPickupPutdownSounds->pPickupSound;
        pPutdownSound = pPickupPutdownSounds->pPutdownSound;
    }
}
