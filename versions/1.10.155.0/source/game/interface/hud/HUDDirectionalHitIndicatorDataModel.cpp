#include "bscore/bstevent.h"
#include "game/interface/hud/huddirectionalhitindicatordatamodel.h"
#include "game/interface/hud/hudmodes.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> uDirectionalHitIndicatorLifespan("uDirectionalHitIndicatorLifespan", 1000u);

BSEventNotifyControl HUDDirectionalHitIndicatorDataModel::ProcessEvent(const HUDModeEvent &arHUDModeEvent,
                                                                       BSTEventSource<HUDModeEvent> *apTEventSource) {
    ValidHUDModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}
