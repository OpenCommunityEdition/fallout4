#include "bsdevices/xprefsettings.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsshader/bsshaderaccumulator.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/precipitation.h"

extern SettingT<INISettingCollection> bRainSplash;

SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);

Precipitation::Precipitation() : fLastCubeSize(4096.0f), fCurrentParticleDensity(1.0f), fLastParticleDensity(1.0f), PrevWetness(0.0f) {
    fCurrentCubeSize = 4096.0f;
}

Precipitation::OcclusionMapData::~OcclusionMapData() {
    delete pCullingProcess;
    spCamera = 0;
}

Precipitation::~Precipitation() {
    spCurrentPrecip = NiPointer<BSGeometry>(0);
    spLastPrecip = NiPointer<BSGeometry>(0);
}

void Precipitation::ToggleRainOcclusion() {
    bool flipped = !bRainOcclusion;
    bRainOcclusion = flipped;
    if (!flipped)
        bClearOcclusionMap = 1 != 0;
}

void Precipitation::ToggleRainSplashes() {
    bool flag = !bRainSplash.uValue.b;
    bRainSplash = flag;
}

void Precipitation::FlushAll() {
    if (spLastPrecip) {
        if (Main::WeatherRootNode())
            Main::WeatherRootNode()->DetachChild(spLastPrecip);
        spLastPrecip = 0;
    }
    if (spCurrentPrecip) {
        if (Main::WeatherRootNode())
            Main::WeatherRootNode()->DetachChild(spCurrentPrecip);
        spCurrentPrecip = 0;
    }
}

NiNode *Precipitation::QParentNode() {
    return Main::WeatherRootNode();
}
