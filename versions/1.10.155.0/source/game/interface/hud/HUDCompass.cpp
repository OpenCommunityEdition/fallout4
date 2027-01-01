#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudcompass.h"
#include "game/interface/hud/hudcomponentbase.h"

SettingT<INISettingCollection> bCompMarkerLog("bCompMarkerLog:Interface", false);
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);

void HUDCompassBase::UpdateDisplayObject() {
    ProcessCompassMarkerFunctor();
    HUDComponentBase::UpdateDisplayObject();
}
