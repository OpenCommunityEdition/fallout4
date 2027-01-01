#include "bscore/bstevent.h"
#include "game/interface/hud/hudexplosivesdatamodel.h"
#include "game/interface/hud/hudmodes.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer("fExplosiveIndicatorRadiusBuffer", 512.0f);
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);
SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage("fExplosiveIndicatorMinDamage", 0.0001f);
SettingT<GameSettingCollection> fExplosiveIndicatorMinTime("fExplosiveIndicatorMinTime", 3.0f);

BSEventNotifyControl HUDExplosivesDataModel::ProcessEvent(const HUDModeEvent &arHUDModeEvent,
                                                          BSTEventSource<HUDModeEvent> *apTEventSource) {
    ValidHUDModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}
