#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/skyobject.h"
#include "shared/sky/stars.h"

SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);

Stars::Stars() {
    spStars = 0;
    fAlpha = 0.0f;
}

void Stars::UnloadGeometry() {
    if (spRoot)
        spRoot->DetachChild(spStars);
    spStars = 0;
}

void Stars::Init(NiNode *apSkyRoot) {
    InitSkyObj(apSkyRoot);
}
