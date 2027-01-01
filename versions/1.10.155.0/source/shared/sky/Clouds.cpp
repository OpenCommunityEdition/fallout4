#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/clouds.h"

SettingT<GameSettingCollection> fWeatherCloudSpeedMax("fWeatherCloudSpeedMax", 0.1f);

Clouds::Clouds() {
    usNumLayers = 0;
    ClearTransTextures();
    ZeroGeo();
    bForceUpdate = false;
}
