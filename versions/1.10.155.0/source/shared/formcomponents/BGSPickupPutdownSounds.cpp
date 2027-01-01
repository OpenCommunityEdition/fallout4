#include "shared/formcomponents/bgspickupputdownsounds.h"

BGSPickupPutdownSounds::BGSPickupPutdownSounds() : pPickupSound(0), pPutdownSound(0) {}

BGSPickupPutdownSounds::~BGSPickupPutdownSounds() {}

void BGSPickupPutdownSounds::InitializeDataComponent() {
    pPickupSound = 0;
    pPutdownSound = 0;
}

void BGSPickupPutdownSounds::ClearDataComponent() {}
