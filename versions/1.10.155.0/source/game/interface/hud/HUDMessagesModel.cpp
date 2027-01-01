#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudmessagesmodel.h"
#include "game/interface/hud/hudmodes.h"

SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);

BSEventNotifyControl HUDMessagesModel::ProcessEvent(const HUDModeEvent &arHUDModeEvent, BSTEventSource<HUDModeEvent> *apTEventSource) {
    MessagesHUDModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}
