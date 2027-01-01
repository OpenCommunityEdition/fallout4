#include "shared/magic/effectsetting.h"
#include "shared/tesforms/objects/bgsprojectile.h"

void EffectSetting::SetProjectile(BGSProjectile *apProjectile) {
    data.pProjectileBase = apProjectile;
    if (apProjectile && (apProjectile->GetData()->iFlags & 0x200000) != 0)
        data.iFlags |= 0x2000000;
    else
        data.iFlags &= ~0x2000000;
}
