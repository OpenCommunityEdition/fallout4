#include "bsmain/bscullingprocess.h"
#include "bsresource/bsresourceentry.h"
#include "bsshader/bsshaderaccumulator.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/precipitation.h"

SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);

Precipitation::Precipitation() : fLastCubeSize(4096.0f), fCurrentParticleDensity(1.0f), fLastParticleDensity(1.0f), PrevWetness(0.0f) {
    fCurrentCubeSize = 4096.0f;
}

Precipitation::OcclusionMapData::~OcclusionMapData() {
    delete pCullingProcess;
    spCamera = 0;
}

NiNode *Precipitation::QParentNode() {
    return Main::WeatherRootNode();
}
