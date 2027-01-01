#include "bsmain/setting.h"
#include "game/ai/combat/barrierprojectile.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fMagicBarrierSpacing;

float BarrierProjectile::GetXOffsetForPillar(unsigned int auiPillar) const {
    return static_cast<float>((auiPillar &1) != 0 ? -1 : 1) * fMagicBarrierSpacing.Float() * static_cast<float>(auiPillar + 1 >> 1);
}
