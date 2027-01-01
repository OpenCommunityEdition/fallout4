#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
SettingT<INISettingCollection> fDebrisDecalTimer("fDebrisDecalTimer:Decals", 2.0f);

namespace {

SettingT<INISettingCollection> fMaxLinearSpeedAfterExplosion("fMaxLinearSpeedAfterExplosion:Explosion", 2000.0f);

}  // namespace
