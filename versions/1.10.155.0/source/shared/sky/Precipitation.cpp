#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/precipitation.h"

SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);

NiNode *Precipitation::QParentNode() {
    return Main::WeatherRootNode();
}
