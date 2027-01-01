#include "game/ai/combat/muzzleflash.h"
#include "shared/tesforms/objects/bgsprojectile.h"

void MuzzleFlash::Enable() {
    if (0.0f >= fEnableTimer) {
        bEnabled = true;
        bUpdateLight = true;
        fDurationTimer = pProjectile->GetData()->fMuzzleFlashDuration;
    }
}
