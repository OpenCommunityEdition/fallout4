#include "bsmain/xinisetting.h"
#include "game/ai/combat/explosion.h"
#include "shared/misc/xgamesetting.h"

extern bool bExplosionFactoriesInitialized;
extern IExplosionFactory *pExplosionFactoriesA[2];

SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
SettingT<INISettingCollection> fDebrisDecalTimer("fDebrisDecalTimer:Decals", 2.0f);

namespace {

void InitializeFactories() {
    if (!bExplosionFactoriesInitialized) {
        bExplosionFactoriesInitialized = true;
        pExplosionFactoriesA[0] = 0;
        pExplosionFactoriesA[1] = 0;
    }
}

SettingT<INISettingCollection> fMaxLinearSpeedAfterExplosion("fMaxLinearSpeedAfterExplosion:Explosion", 2000.0f);

}  // namespace
